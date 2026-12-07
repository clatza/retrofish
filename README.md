<p align="center"><img src="docs/es/assets/logo.svg" width="128" alt="Retrofish"></p>

# Retrofish

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.24954527.svg)](https://doi.org/10.5281/zenodo.24954527)

**ES** · Stockfish en consolas retro: un port jugable de Stockfish 11 para consolas caseras y portátiles
con hasta 64 MB de RAM (de Game Boy Advance a Xbox, pasando por N64, PlayStation, Dreamcast y PSP), y
un estudio abierto de su velocidad y su Elo en cada una. Todo documentado: wiki, bitácora y publicaciones con DOI.

**EN** · Stockfish on retro consoles: a playable Stockfish 11 port for home and handheld consoles with up
to 64 MB of RAM (from Game Boy Advance to Xbox, through N64, PlayStation, Dreamcast and PSP), and an
open study of its speed and Elo on each. Everything documented: wiki, log and publications with DOIs.

🌐 Sitio / Site: https://clatza.github.io/retrofish/ ([English](https://clatza.github.io/retrofish/en/))

## Estructura / Layout

| Carpeta / Folder | Contenido / Contents |
|---|---|
| `docs/es`, `docs/en` | Sitio (wiki + bitácora) en español e inglés / Site (wiki + log) in Spanish and English |
| `engine/sf11` | Stockfish 11 con recortes de memoria configurables (`retrofish.h`) / Stockfish 11 with configurable memory cuts |
| `data/` | Resultados de mediciones / Measurement results |
| `tools/` | Scripts de medición y del logo / Measurement and logo scripts |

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
