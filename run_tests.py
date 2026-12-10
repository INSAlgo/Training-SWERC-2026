import argparse
import re
import shutil
import subprocess
import sys
import tempfile
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
CONTESTS_DIR = HERE / "contests"
IGNORED_DIRS = {"submissions", "output_validators", "solutions"}

DEFAULT_TIME_LIMIT = 1
CHECKER_TIME_LIMIT = 30

USE_COLOR = sys.stdout.isatty()
COLORS = {"OK": "32", "WA": "31", "TLE": "33", "RE": "35"}


def color(text, code):
    return f"\033[{code}m{text}\033[0m" if USE_COLOR else text


def clip(text, limit=300):
    text = text.strip()
    return text if len(text) <= limit else text[:limit] + f"... [{len(text)} caractères]"


def compile_source(source, compiler, flags):
    """Compile un fichier C/C++ et renvoie le chemin du binaire."""
    if shutil.which(compiler) is None:
        sys.exit(f"{compiler} est introuvable : installez-le pour compiler {source.name}")
    directory = Path(tempfile.mkdtemp(prefix="insalgo-"))
    binary = directory / source.stem
    proc = subprocess.run(
        [compiler, "-O2", *flags, "-o", str(binary), str(source), "-lm"],
        check=False, capture_output=True,
        text=True,
    )
    if proc.returncode != 0:
        message = (proc.stderr or proc.stdout).strip() or f"échec de {compiler}"
        sys.exit(f"Erreur de compilation de {source} :\n{message}")
    return binary


def command_for(solution):
    """Commande à lancer pour un .py, .c ou .cpp."""
    if solution.suffix == ".py":
        return [sys.executable, str(solution)]
    if solution.suffix == ".c":
        print("Compilation...", flush=True)
        return [str(compile_source(solution, "gcc", ["-std=c11"]))]
    if solution.suffix in (".cpp", ".cc"):
        print("Compilation...", flush=True)
        return [str(compile_source(solution, "g++", ["-std=c++17"]))]
    sys.exit(f"Extension non gérée : {solution.suffix} (attendu : .py, .c ou .cpp)")


def run_one(command, input_path, time_limit):
    """Retourne (verdict, durée, stdout, stderr)."""
    with open(input_path, "rb") as f:
        start = time.perf_counter()
        try:
            proc = subprocess.run(
                command,
                check=False, stdin=f,
                capture_output=True,
                timeout=time_limit,
            )
        except subprocess.TimeoutExpired:
            return "TLE", time.perf_counter() - start, "", ""
        elapsed = time.perf_counter() - start
    out = proc.stdout.decode(errors="replace")
    err = proc.stderr.decode(errors="replace")
    if proc.returncode != 0:
        return "RE", elapsed, out, err
    return "OK", elapsed, out, err


def run_checker(checker, input_path, out, answer_path):
    """Lance un output validator Kattis/DOMjudge (checker in ans feedback_dir < out).

    Code de retour 42 : accepté, 43 : mauvaise réponse. Retourne (accepté, message).
    """
    with tempfile.TemporaryDirectory(prefix="insalgo-feedback-") as feedback_dir:
        try:
            proc = subprocess.run(
                [str(checker), str(input_path), str(answer_path), feedback_dir + "/"],
                input=out, check=False, capture_output=True, text=True,
                timeout=CHECKER_TIME_LIMIT,
            )
        except subprocess.TimeoutExpired:
            return False, "le checker a dépassé le temps imparti"
        judge_message = Path(feedback_dir) / "judgemessage.txt"
        message = judge_message.read_text() if judge_message.is_file() else ""
    message = (message or proc.stderr or proc.stdout).strip()
    if proc.returncode not in (42, 43):
        message = f"le checker a échoué (code {proc.returncode}) : {message}"
    return proc.returncode == 42, message


def read_ini(path):
    """Lit les lignes `clé = valeur` d'un domjudge-problem.ini."""
    values = {}
    if path.is_file():
        for line in path.read_text().splitlines():
            key, sep, value = line.partition("=")
            if sep:
                values[key.strip()] = value.strip().strip("'\"")
    return values


def time_limit_for(problem_dir, ini):
    """Limite du contest (domjudge-problem.ini, puis .timelimit), sinon la limite par défaut."""
    candidates = [ini.get("timelimit")]
    legacy = problem_dir / ".timelimit"
    if legacy.is_file():
        candidates.append(legacy.read_text().strip())
    for value in candidates:
        try:
            return float(value)
        except (TypeError, ValueError):
            pass
    return DEFAULT_TIME_LIMIT


def is_interactive(problem_dir):
    if (problem_dir / "output_validators" / "interactor.cpp").is_file():
        return True
    yaml = problem_dir / "problem.yaml"
    return yaml.is_file() and re.search(r"^validation:.*interactive", yaml.read_text(), re.M) is not None


def find_tests(problem_dir):
    """Tous les .in du problème, échantillons d'abord puis par numéro."""
    def key(path):
        rel = path.relative_to(problem_dir)
        number = re.match(r"\d+", path.stem)
        return ("sample" not in rel.parts, str(rel.parent), int(number.group()) if number else -1, path.stem)

    inputs = [
        path for path in problem_dir.rglob("*.in")
        if not IGNORED_DIRS.intersection(path.relative_to(problem_dir).parts)
    ]
    return sorted(inputs, key=key)


def test_label(problem_dir, path):
    parts = path.relative_to(problem_dir).with_suffix("").parts
    if parts and parts[0] == "data":
        parts = parts[1:]
    return "/".join(parts)


def list_contests():
    if not CONTESTS_DIR.is_dir():
        return []
    return sorted(d.name for d in CONTESTS_DIR.iterdir() if d.is_dir() and not d.name.startswith("."))


def resolve_contest(name):
    contests = list_contests()
    if name in contests:
        return CONTESTS_DIR / name
    matches = [c for c in contests if c.startswith(name)]
    if len(matches) == 1:
        return CONTESTS_DIR / matches[0]
    available = ", ".join(contests) or "aucun"
    if matches:
        sys.exit(f"Contest ambigu : {name} ({', '.join(matches)})")
    sys.exit(f"Contest inconnu : {name} (disponibles : {available})")


def list_problems(contest_dir):
    return sorted(
        d.name for d in contest_dir.iterdir()
        if d.is_dir() and d.name not in IGNORED_DIRS and not d.name.startswith(".")
    )


def main():
    parser = argparse.ArgumentParser(description="Teste une solution Python, C ou C++ sur les tests d'un problème.")
    parser.add_argument("contest", help=f"dossier de contests/ (ex : {', '.join(list_contests()) or 'swerc2022'})")
    parser.add_argument("problem", help="lettre du problème, comme dans le problemset du contest")
    parser.add_argument("solution", help="fichier à tester (ex : a.py, a.c ou a.cpp)")
    parser.add_argument("-v", "--verbose", action="store_true", help="détaille les tests échoués")
    args = parser.parse_args()

    contest_dir = resolve_contest(args.contest)
    letters = list_problems(contest_dir)
    letter = args.problem.upper()
    if letter not in letters:
        sys.exit(f"Problème inconnu : {args.problem} (disponibles dans {contest_dir.name} : {' '.join(letters)})")
    problem_dir = contest_dir / letter

    solution = Path(args.solution)
    if not solution.is_file():
        sys.exit(f"Fichier introuvable : {solution}")

    ini = read_ini(problem_dir / "domjudge-problem.ini")
    name = ini.get("name", letter)
    if is_interactive(problem_dir):
        sys.exit(f"Problème {letter} ({name}) interactif : non supporté par ce script.")

    inputs = find_tests(problem_dir)
    if not inputs:
        sys.exit("Aucun test trouvé.")

    time_limit = time_limit_for(problem_dir, ini)
    command = command_for(solution)
    checker_source = problem_dir / "output_validators" / "checker.cpp"
    checker = None
    if checker_source.is_file():
        print("Compilation du checker...", flush=True)
        # Les anciens testlib.h n'incluent pas <cstdint>, requis par les gcc récents.
        checker = compile_source(checker_source, "g++", ["-std=c++17", "-include", "cstdint"])

    judge = "checker" if checker else "comparaison token par token"
    print(f"{contest_dir.name} - problème {letter} ({name}) - {solution} - limite : {time_limit:g}s par test - {judge}\n")
    passed = 0
    for path in inputs:
        verdict, elapsed, out, err = run_one(command, path, time_limit)
        expected_path = path.with_suffix(".ans")
        if not expected_path.exists():
            expected_path = path.with_suffix(".out")
        expected = expected_path.read_text() if expected_path.exists() else None
        checker_message = ""
        if verdict == "OK" and expected is not None:
            if checker:
                accepted, checker_message = run_checker(checker, path, out, expected_path)
            else:
                accepted = out.split() == expected.split()
            if not accepted:
                verdict = "WA"
        if verdict == "OK":
            passed += 1

        label = color(f"{verdict:<3}", COLORS[verdict])
        time_str = f">{time_limit:g}s" if verdict == "TLE" else f"{elapsed:.3f}s"
        print(f"  {label}  {test_label(problem_dir, path):<45} {time_str:>8}")

        if args.verbose and verdict != "OK":
            if verdict == "WA":
                if checker_message:
                    print(f"        checker : {clip(checker_message)}")
                print(f"        attendu : {clip(expected)}")
                print(f"        obtenu  : {clip(out)}")
            elif verdict == "RE":
                print(f"        erreur  : {clip(err, 600)}")
            if path.stat().st_size < 400:
                print("        entrée  :")
                print("\n".join("          " + line for line in path.read_text().splitlines()))

    total = len(inputs)
    summary = f"\n{passed}/{total} tests réussis"
    print(color(summary, "32" if passed == total else "31"))
    sys.exit(0 if passed == total else 1)


if __name__ == "__main__":
    main()
