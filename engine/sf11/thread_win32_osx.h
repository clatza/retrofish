/*
  Stockfish, a UCI chess playing engine derived from Glaurung 2.1
  Copyright (C) 2004-2008 Tord Romstad (Glaurung author)
  Copyright (C) 2008-2015 Marco Costalba, Joona Kiiski, Tord Romstad
  Copyright (C) 2015-2020 Marco Costalba, Joona Kiiski, Gary Linscott, Tord Romstad

  Stockfish is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  Stockfish is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef THREAD_WIN32_OSX_H_INCLUDED
#define THREAD_WIN32_OSX_H_INCLUDED

#include <thread>

/// On OSX threads other than the main thread are created with a reduced stack
/// size of 512KB by default, this is too low for deep searches, which require
/// somewhat more than 1MB stack, so adjust it to TH_STACK_SIZE.
/// The implementation calls pthread_create() with the stack size parameter
/// equal to the linux 8MB default, on platforms that support it.

// Retrofish: en KallistiOS (Dreamcast) los hilos nacen con 32 KB de pila y
// pthread_attr_setstacksize() no hace nada, así que se crean con thd_create_ex().
#if defined(RF_KOS_THREADS)

#include <kos/thread.h>
#include <utility>

#ifndef RF_THREAD_STACK_KB
#define RF_THREAD_STACK_KB 2048
#endif

template <class T, class P = std::pair<T*, void(T::*)()>>
void* start_routine(void* ptr)
{
   P* p = reinterpret_cast<P*>(ptr);
   (p->first->*(p->second))();
   delete p;
   return NULL;
}

class NativeThread {

   kthread_t* thread;

public:
  template<class T, class P = std::pair<T*, void(T::*)()>>
  explicit NativeThread(void(T::*fun)(), T* obj) {
    kthread_attr_t attr = {};
    attr.create_detached = false;
    attr.stack_size = size_t(RF_THREAD_STACK_KB) * 1024;
    attr.stack_ptr = NULL;
    attr.prio = PRIO_DEFAULT;
    attr.label = "stockfish";
    thread = thd_create_ex(&attr, start_routine<T>, new P(obj, fun));
  }
  void join() { thd_join(thread, NULL); }
};

#elif defined(__APPLE__) || defined(__MINGW32__) || defined(__MINGW64__) || defined(RF_THREAD_STACK_KB)

#include <pthread.h>

#ifdef RF_THREAD_STACK_KB
static const size_t TH_STACK_SIZE = size_t(RF_THREAD_STACK_KB) * 1024;
#else
static const size_t TH_STACK_SIZE = 8 * 1024 * 1024;
#endif

template <class T, class P = std::pair<T*, void(T::*)()>>
void* start_routine(void* ptr)
{
   P* p = reinterpret_cast<P*>(ptr);
   (p->first->*(p->second))(); // Call member function pointer
   delete p;
   return NULL;
}

class NativeThread {

   pthread_t thread;

public:
  template<class T, class P = std::pair<T*, void(T::*)()>>
  explicit NativeThread(void(T::*fun)(), T* obj) {
    pthread_attr_t attr_storage, *attr = &attr_storage;
    pthread_attr_init(attr);
    pthread_attr_setstacksize(attr, TH_STACK_SIZE);
    pthread_create(&thread, attr, start_routine<T>, new P(obj, fun));
  }
  void join() { pthread_join(thread, NULL); }
};

#else // Default case: use STL classes

typedef std::thread NativeThread;

#endif

#endif // #ifndef THREAD_WIN32_OSX_H_INCLUDED
