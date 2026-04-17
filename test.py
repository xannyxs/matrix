import subprocess
import numpy as np
import argparse


def run_cpp(exercise, stdin):
    result = subprocess.run(
        ["./matrix", exercise, "--test"], input=stdin, capture_output=True, text=True
    )
    output = {}
    for line in result.stdout.strip().split("\n"):
        key, val = line.split(":")
        output[key] = np.array(list(map(float, val.strip("[]").split(","))))
    return output


def check(name, cpp, expected, verbose):
    match = np.allclose(cpp, expected, atol=1e-5)
    status = "\033[32m✓\033[0m" if match else "\033[31m✗\033[0m"
    print(f"  {status} {name}")
    if verbose or not match:
        print(f"      C++:   {cpp}")
        print(f"      numpy: {expected}")


EX00_CASES = [
    {"u": [2.0, 3.0], "v": [5.0, 7.0], "scalar": 2.0},
    {"u": [0.0, 0.0], "v": [0.0, 0.0], "scalar": 0.0},
    {"u": [-1.0, 5.0], "v": [3.0, -2.0], "scalar": 3.0},
]


def test_ex00(verbose):
    print("\n=== Exercise 00 - Add, Subtract, Scale ===")
    for i, case in enumerate(EX00_CASES):
        u = np.array(case["u"])
        v = np.array(case["v"])
        s = case["scalar"]

        stdin = f"{u[0]} {u[1]} {v[0]} {v[1]} {s}"
        cpp = run_cpp("ex00", stdin)

        print(f"\n  Case {i + 1}: u={u} v={v} scalar={s}")
        check("add", cpp["add"], u + v, verbose)
        check("sub", cpp["sub"], u - v, verbose)
        check("scale", cpp["scl"], u * s, verbose)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("-v", "--verbose", action="store_true", help="Show values")
    parser.add_argument("--ex", nargs="+", default=["ex00"], help="Exercises to run")
    args = parser.parse_args()

    if "ex00" in args.ex:
        test_ex00(args.verbose)
