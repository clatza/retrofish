#!/bin/sh
# Retrofish: compila el toolchain de Dreamcast (GCC 14.2 sh-elf + newlib 4.4 + KallistiOS v2.1.1)
# usando los tarballs de código fuente que trae Ubuntu 24.04, sin descargar nada de gnu.org.
# Uso: sudo tools/dc-toolchain.sh   (instala en /opt/toolchains/dc y deja KOS en $KOS_DIR)
set -e
KOS_DIR=${KOS_DIR:-$HOME/kos}
apt-get install -y gcc-14-source binutils-source newlib-source libgmp-dev libmpfr-dev libmpc-dev \
  libisl-dev texinfo flex bison meson ninja-build libisofs-dev pkg-config
[ -d "$KOS_DIR" ] || git clone --depth 1 --branch v2.1.1 https://github.com/KallistiOS/KallistiOS "$KOS_DIR"
cd "$KOS_DIR/utils/dc-chain"
cp Makefile.default.cfg Makefile.cfg
sed -i 's/^toolchain_profile=stable/toolchain_profile=14.2.0/; s/^makejobs=2/makejobs=4/' Makefile.cfg
sed -i 's/^sh_binutils_ver=2.43/sh_binutils_ver=2.42/' profiles/profile.14.2.0.mk
cp /usr/src/binutils/binutils-2.42.tar.xz /usr/src/gcc-14/gcc-14.2.0.tar.xz .
xz -dc /usr/src/newlib/newlib-4.4.0.20231231.tar.xz | gzip -1 > newlib-4.4.0.20231231.tar.gz
tar xf gcc-14.2.0.tar.xz && touch gcc-14.2.0/gcc_download.stamp   # usa GMP/MPFR/MPC del sistema
cp gcc-14.2.0/config.guess . && chmod +x config.guess
make build
cd "$KOS_DIR"
cp doc/environ.sh.sample environ.sh
sed -i "s#^export KOS_BASE=.*#export KOS_BASE=\"$KOS_DIR\"#" environ.sh
. ./environ.sh && make
# mkdcdisc (para generar .cdi)
git clone --depth 1 https://gitlab.com/simulant/mkdcdisc.git /tmp/mkdcdisc
cd /tmp/mkdcdisc && meson setup builddir && meson compile -C builddir
echo "Listo. Para compilar Retrofish: . $KOS_DIR/environ.sh && make -C platform/dreamcast"
