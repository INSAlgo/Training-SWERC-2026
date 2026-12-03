# NWERC 2026 — entraînement

Problèmes du Northwestern Europe Regional Contest 2026, identifiés par leur lettre dans [nwerc2026-problemset.pdf](./nwerc2026-problemset.pdf).

| Lettre | Problème | Tests |
| --- | --- | --- |
| A | Autobahn | `data/A` |
| B | Branch Manager | `data/B` |
| C | Casting Spells | `data/C` |
| D | DB Adventures | `data/D` |
| E | Explosive Experiment | `data/E` |
| F | Fighting Food Waste | `data/F` |
| G | German Bureaucracy | `data/G` |
| H | Have You Been To Baden-Württemberg? | `data/H` |
| I | Involuted Interference | `data/I` |
| J | Journeying Contestant Problem | `data/J` |
| K | Karlsruhe Commute | `data/K` |
| L | Long Shot | `data/L` |

Chaque dossier `data/<lettre>/` contient directement les tests du contest (`*.in` et `*.out`), échantillons et secrets. La limite de temps est celle du contest, lue dans `.timelimit`.

## Tester une solution

La solution lit l'entrée sur `stdin` et écrit sur `stdout`.

```bash
python3 run_tests.py A a.py
python3 run_tests.py A a.c    # compilé avec gcc -O2 -std=c11
```

`-v` affiche l'entrée, la sortie attendue et la sortie obtenue pour les tests échoués.

Verdicts : `OK`, `WA`, `TLE`, `RE`.

La comparaison est token par token avec la sortie du jury. Les problèmes à plusieurs réponses valides (E, G, J) et le problème interactif I ne sont pas jugés comme au contest par ce script : I se teste avec `data/involutedinterference/attachments/testing_tool.py`.
