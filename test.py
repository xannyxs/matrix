import subprocess
import numpy as np
import argparse
import json

EX00_CASES = [
    {"u": [2.0, 3.0], "v": [5.0, 7.0], "scalar": 2.0},
    {"u": [0.0, 0.0], "v": [0.0, 0.0], "scalar": 0.0},
    {"u": [-1.0, 5.0], "v": [3.0, -2.0], "scalar": 3.0},
]

EX00_MATRIX_CASES = [
    {"u": [[1.0, 2.0], [3.0, 4.0]], "v": [[7.0, 4.0], [-2.0, 2.0]], "scalar": 2.0},
    {"u": [[0.0, 0.0], [0.0, 0.0]], "v": [[0.0, 0.0], [0.0, 0.0]], "scalar": 0.0},
    {"u": [[-1.0, 5.0], [3.0, 2.0]], "v": [[1.0, -5.0], [-3.0, 8.0]], "scalar": 3.0},
]


EX01_CASES = [
    {
        "vecs": [[1.0, 0.0, 0.0], [0.0, 1.0, 0.0], [0.0, 0.0, 1.0]],
        "coefs": [10.0, -2.0, 0.5],
        "expected": [10.0, -2.0, 0.5],
    },
    {
        "vecs": [[1.0, 2.0, 3.0], [0.0, 10.0, -100.0]],
        "coefs": [10.0, -2.0],
        "expected": [10.0, 0.0, 230.0],
    },
]


def run_cpp(exercise, stdin):
    result = subprocess.run(
        ["./matrix", exercise, "--test"], input=stdin, capture_output=True, text=True
    )
    output = {}
    for line in result.stdout.strip().split("\n"):
        key, val = line.split(":")
        output[key] = np.array(json.loads(val))
    return output


def check(name, cpp, expected, verbose):
    match = np.allclose(cpp, expected, atol=1e-5)
    status = "\033[32m✓\033[0m" if match else "\033[31m✗\033[0m"
    print(f"  {status} {name}")
    if verbose or not match:
        print(f"      C++:   {cpp}")
        print(f"      numpy: {expected}")


def test_ex00(verbose):
    print("\n=== Exercise 00 - Add, Subtract, Scale ===")

    print("\n  -- Vectors --")
    for i, case in enumerate(EX00_CASES):
        u = np.array(case["u"])
        v = np.array(case["v"])
        s = case["scalar"]
        stdin = f"vec {u[0]} {u[1]} {v[0]} {v[1]} {s}"
        cpp = run_cpp("ex00", stdin)
        print(f"\n  Case {i + 1}: u={u} v={v} scalar={s}")
        check("vec_add", cpp["vec_add"], u + v, verbose)
        check("vec_sub", cpp["vec_sub"], u - v, verbose)
        check("vec_scl", cpp["vec_scl"], u * s, verbose)

    print("\n  -- Matrices --")
    for i, case in enumerate(EX00_MATRIX_CASES):
        u = np.array(case["u"])
        v = np.array(case["v"])
        s = case["scalar"]
        stdin = (
            f"mat {u[0][0]} {u[0][1]} {u[1][0]} {u[1][1]} "
            f"{v[0][0]} {v[0][1]} {v[1][0]} {v[1][1]} {s}"
        )
        cpp = run_cpp("ex00", stdin)
        print(f"\n  Case {i + 1}: u={u.tolist()} v={v.tolist()} scalar={s}")
        check("mat_add", cpp["mat_add"], u + v, verbose)
        check("mat_sub", cpp["mat_sub"], u - v, verbose)
        check("mat_scl", cpp["mat_scl"], u * s, verbose)


def test_ex01(verbose):
    print("\n=== Exercise 01 - Linear Combination ===")
    for i, case in enumerate(EX01_CASES):
        vecs = np.array(case["vecs"])
        coefs = np.array(case["coefs"])
        expected = np.array(case["expected"])

        num_vecs, dim = vecs.shape
        stdin = f"{num_vecs} {dim}\n"
        for vec in vecs:
            stdin += " ".join(map(str, vec)) + "\n"
        stdin += " ".join(map(str, coefs))

        cpp = run_cpp("ex01", stdin)
        numpy_result = np.dot(coefs, vecs)

        print(f"\n  Case {i + 1}: vecs={vecs.tolist()} coefs={coefs.tolist()}")
        check("linear_combination", cpp["lc"], numpy_result, verbose)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("-v", "--verbose", action="store_true", help="Show values")
    parser.add_argument("--ex", nargs="+", default=["ex00"], help="Exercises to run")
    args = parser.parse_args()

    if "ex00" in args.ex:
        test_ex00(args.verbose)
    if "ex01" in args.ex:
        test_ex01(args.verbose)
