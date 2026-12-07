<p align="center"><img src="docs/es/assets/logo.svg" width="128" alt="Retrofish"></p>

# Retrofish

**ES** · ¿Qué tan bien juega ajedrez un motor moderno en una consola de los 90? Retrofish lleva
Stockfish 11 a Dreamcast, Nintendo 64, PlayStation y Sega Saturn, mide su velocidad y su Elo, y lo
documenta todo: wiki, bitácora y publicaciones con DOI.

**EN** · How well does a modern chess engine play on a 1990s console? Retrofish ports Stockfish 11 to
Dreamcast, Nintendo 64, PlayStation and Sega Saturn, measures its speed and Elo, and documents
everything: wiki, log and publications with DOIs.

🌐 Sitio / Site: https://clatza.github.io/retrofish/ ([English](https://clatza.github.io/retrofish/en/))

## Estructura / Layout

| Carpeta / Folder | Contenido / Contents |
|---|---|
| `docs/es`, `docs/en` | Sitio (wiki + bitácora) en español e inglés / Site (wiki + log) in Spanish and English |
| `tools/` | Utilidades (p. ej. generador del logo) / Utilities (e.g. logo generator) |

## Compilar el sitio / Build the site

```sh
pip install -r requirements.txt
mkdocs serve                      # español
mkdocs serve -f mkdocs.en.yml     # English
```

## Citar / Cite

Ver / See [`CITATION.cff`](CITATION.cff). Cada release tiene DOI en Zenodo / Each release has a Zenodo DOI.

## Licencias / Licenses

Código / Code: GPLv3 ([LICENSE](LICENSE)). Textos / Docs: CC BY 4.0 ([LICENSE-docs.md](LICENSE-docs.md)).
Proyecto independiente, sin afiliación con Stockfish. / Independent project, not affiliated with Stockfish.
