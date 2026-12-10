# Entraînement SWERC 2026

Contests d'entraînement, chacun dans `contests/<contest>/`, testables avec le même script `run_tests.py`.

## Organisation

```
contests/
  <contest>/
    problemset.pdf
    <lettre>/
      domjudge-problem.ini     nom et limite de temps
      *.in, *.out|*.ans        tests (à la racine ou dans data/sample, data/secret)
      output_validators/       checker.cpp ou interactor.cpp (optionnel)
      submissions/             solutions du jury (optionnel)
    solutions/                 vos solutions
```

### Ajouter un contest

1. Créer `contests/<contest>/` et y mettre le `problemset.pdf`.
2. Dézipper chaque package de problème (format DOMjudge/Kattis) dans `contests/<contest>/<lettre>/` :
   `unzip A.zip -d contests/<contest>/A`
3. Si le package n'a pas de `domjudge-problem.ini`, en créer un :
   ```
   name = Nom du problème
   timelimit = 2.0
   ```

## Tester une solution

La solution lit l'entrée sur `stdin` et écrit sur `stdout`.

```bash
python3 run_tests.py swerc2022 A contests/swerc2022/solutions/a.py
python3 run_tests.py swerc A a.c      # préfixe de contest accepté, gcc -O2 -std=c11
python3 run_tests.py nwerc2026 D d.cpp  # g++ -O2 -std=c++17
```

`-v` affiche l'entrée, la sortie attendue et la sortie obtenue pour les tests échoués.

Verdicts : `OK`, `WA`, `TLE`, `RE`. La limite de temps est celle du contest (`domjudge-problem.ini`).

Si le problème a un `output_validators/checker.cpp`, il est compilé et utilisé pour juger, avec la convention Kattis/DOMjudge (`checker in ans feedback_dir < sortie`, code 42 = accepté, 43 = refusé). Sinon, la comparaison est token par token avec la sortie du jury. Les problèmes interactifs ne sont pas supportés.

## Contests

### NWERC 2026 — `nwerc2026`

| Lettre | Problème | Remarque |
| --- | --- | --- |
| A | Autobahn | |
| B | Branch Manager | |
| C | Casting Spells | |
| D | DB Adventures | |
| E | Explosive Experiment | plusieurs réponses valides, pas de checker |
| F | Fighting Food Waste | |
| G | German Bureaucracy | plusieurs réponses valides, pas de checker |
| H | Have You Been To Baden-Württemberg? | |
| I | Involuted Interference | interactif, pas d'interactor |
| J | Journeying Contestant Problem | plusieurs réponses valides, pas de checker |
| K | Karlsruhe Commute | |
| L | Long Shot | |

### SWERC 2022-2023 — `swerc2022`

| Lettre | Problème | Remarque |
| --- | --- | --- |
| A | Walking Boy | |
| B | Uniform Chemistry | checker |
| C | Another Wine Tasting Event | checker |
| D | Crossing the Railways | |
| E | Spinach Pizza | interactif (non supporté) |
| F | Beppa and SwerChat | |
| G | Parmigiana With Seafood | |
| H | Controllers | |
| I | Library game | interactif (non supporté) |
| J | Italian Data Centers | |
| K | Train Splitting | checker |
| L | Vittorio Plays with LEGO Bricks | |
