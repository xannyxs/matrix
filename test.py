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
    {
        "vecs": [[1.5, -2.0], [3.0, 4.0], [-1.0, 0.5]],
        "coefs": [2.0, 0.0, -3.0],
        "expected": [6.0, -5.5],
    },
]


EX02_SCALAR_CASES = [
    {"u": 0.0, "v": 1.0, "t": 0.0},
    {"u": 0.0, "v": 1.0, "t": 1.0},
    {"u": 0.0, "v": 1.0, "t": 0.5},
    {"u": 21.0, "v": 42.0, "t": 0.3},
]
EX02_VEC_CASES = [
    {"u": [2.0, 1.0], "v": [4.0, 2.0], "t": 0.3},
]
EX02_MAT_CASES = [
    {"u": [[2.0, 1.0], [3.0, 4.0]], "v": [[20.0, 10.0], [30.0, 40.0]], "t": 0.5},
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


def test_ex02(verbose):
    print("\n=== Exercise 02 - Linear Interpolation ===")

    print("\n  -- Scalars --")
    for i, case in enumerate(EX02_SCALAR_CASES):
        u, v, t = case["u"], case["v"], case["t"]
        stdin = f"scalar {u} {v} {t}"
        cpp = run_cpp("ex02", stdin)
        expected = np.array(u + t * (v - u))
        print(f"\n  Case {i + 1}: u={u} v={v} t={t}")
        check("lerp", cpp["lerp"], expected, verbose)

    print("\n  -- Vectors --")
    for i, case in enumerate(EX02_VEC_CASES):
        u, v, t = np.array(case["u"]), np.array(case["v"]), case["t"]
        dim = len(u)
        stdin = f"vec {dim} {' '.join(map(str, u))} {' '.join(map(str, v))} {t}"
        cpp = run_cpp("ex02", stdin)
        expected = u + t * (v - u)
        print(f"\n  Case {i + 1}: u={u.tolist()} v={v.tolist()} t={t}")
        check("lerp", cpp["lerp"], expected, verbose)

    print("\n  -- Matrices --")
    for i, case in enumerate(EX02_MAT_CASES):
        u, v, t = np.array(case["u"]), np.array(case["v"]), case["t"]
        rows, cols = u.shape
        stdin = (
            f"mat {rows} {cols} "
            f"{' '.join(map(str, u.flatten()))} "
            f"{' '.join(map(str, v.flatten()))} {t}"
        )
        cpp = run_cpp("ex02", stdin)
        expected = u + t * (v - u)
        print(f"\n  Case {i + 1}: u={u.tolist()} v={v.tolist()} t={t}")
        check("lerp", cpp["lerp"], expected, verbose)


EX03_CASES = [
    {"u": [0.0, 0.0], "v": [1.0, 1.0]},
    {"u": [1.0, 1.0], "v": [1.0, 1.0]},
    {"u": [-1.0, 6.0], "v": [3.0, 2.0]},
]


def test_ex03(verbose):
    print("\n=== Exercise 03 - Dot Product ===")
    for i, case in enumerate(EX03_CASES):
        u, v = np.array(case["u"]), np.array(case["v"])
        dim = len(u)
        stdin = f"{dim} {' '.join(map(str, u))} {' '.join(map(str, v))}"
        cpp = run_cpp("ex03", stdin)
        expected = np.dot(u, v)
        print(f"\n  Case {i + 1}: u={u.tolist()} v={v.tolist()}")
        check("dot", cpp["dot"], expected, verbose)


EX05_CASES = [
    {"u": [1.0, 0.0], "v": [1.0, 0.0]},
    {"u": [1.0, 0.0], "v": [0.0, 1.0]},
    {"u": [-1.0, 1.0], "v": [1.0, -1.0]},
    {"u": [2.0, 1.0], "v": [4.0, 2.0]},
    {"u": [1.0, 2.0, 3.0], "v": [4.0, 5.0, 6.0]},
]


def test_ex05(verbose):
    print("\n=== Exercise 05 - Angle Cosine ===")
    for i, case in enumerate(EX05_CASES):
        u, v = np.array(case["u"]), np.array(case["v"])
        dim = len(u)
        stdin = f"{dim} {' '.join(map(str, u))} {' '.join(map(str, v))}"
        cpp = run_cpp("ex05", stdin)
        expected = np.dot(u, v) / (np.linalg.norm(u) * np.linalg.norm(v))
        print(f"\n  Case {i + 1}: u={u.tolist()} v={v.tolist()}")
        check("angle_cos", cpp["angle_cos"], expected, verbose)


EX04_CASES = [
    {"u": [0.0, 0.0, 0.0]},
    {"u": [1.0, 2.0, 3.0]},
    {"u": [-1.0, -2.0]},
]


def test_ex04(verbose):
    print("\n=== Exercise 04 - Norm ===")
    for i, case in enumerate(EX04_CASES):
        u = np.array(case["u"])
        dim = len(u)
        stdin = f"{dim} {' '.join(map(str, u))}"
        cpp = run_cpp("ex04", stdin)
        print(f"\n  Case {i + 1}: u={u.tolist()}")
        check("norm_1", cpp["norm_1"], np.linalg.norm(u, 1), verbose)
        check("norm", cpp["norm"], np.linalg.norm(u), verbose)
        check("norm_inf", cpp["norm_inf"], np.linalg.norm(u, np.inf), verbose)


EX06_CASES = [
    {"u": [0.0, 0.0, 1.0], "v": [1.0, 0.0, 0.0]},
    {"u": [1.0, 2.0, 3.0], "v": [4.0, 5.0, 6.0]},
    {"u": [4.0, 2.0, -3.0], "v": [-2.0, -5.0, 16.0]},
]


def test_ex06(verbose):
    print("\n=== Exercise 06 - Cross Product ===")
    for i, case in enumerate(EX06_CASES):
        u, v = np.array(case["u"]), np.array(case["v"])
        stdin = f"{' '.join(map(str, u))} {' '.join(map(str, v))}"
        cpp = run_cpp("ex06", stdin)
        expected = np.cross(u, v)
        print(f"\n  Case {i + 1}: u={u.tolist()} v={v.tolist()}")
        check("cross", cpp["cross"], expected, verbose)


EX07_MUL_VEC_CASES = [
    {"u": [[1.0, 0.0], [0.0, 1.0]], "v": [4.0, 2.0]},
    {"u": [[2.0, 0.0], [0.0, 2.0]], "v": [4.0, 2.0]},
    {"u": [[2.0, -2.0], [-2.0, 2.0]], "v": [4.0, 2.0]},
    # Non-symmetric and non-square: catch A^T * v mistakes
    {"u": [[1.0, 2.0], [3.0, 4.0]], "v": [1.0, 1.0]},
    {"u": [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]], "v": [1.0, 1.0, 1.0]},
    {"u": [[1.0, 2.0], [3.0, 4.0], [5.0, 6.0]], "v": [2.0, -1.0]},
]

EX07_MUL_MAT_CASES = [
    {"u": [[1.0, 0.0], [0.0, 1.0]], "v": [[1.0, 0.0], [0.0, 1.0]]},
    {"u": [[1.0, 0.0], [0.0, 1.0]], "v": [[2.0, 1.0], [4.0, 2.0]]},
    {"u": [[3.0, -5.0], [6.0, 8.0]], "v": [[2.0, 1.0], [4.0, 2.0]]},
    {"u": [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]], "v": [[7.0, 8.0], [9.0, 10.0], [11.0, 12.0]]},
]


def test_ex07(verbose):
    print("\n=== Exercise 07 - Linear Map / Matrix Multiply ===")

    print("\n  -- Matrix × Vector --")
    for i, case in enumerate(EX07_MUL_VEC_CASES):
        u = np.array(case["u"])
        v = np.array(case["v"])
        rows, cols = u.shape
        dim = len(v)
        stdin = (
            f"mul_vec {rows} {cols} {' '.join(map(str, u.flatten()))} "
            f"{dim} {' '.join(map(str, v))}"
        )
        cpp = run_cpp("ex07", stdin)
        expected = u @ v
        print(f"\n  Case {i + 1}: u={u.tolist()} v={v.tolist()}")
        check("mul_vec", cpp["mul_vec"], expected, verbose)

    print("\n  -- Matrix × Matrix --")
    for i, case in enumerate(EX07_MUL_MAT_CASES):
        u = np.array(case["u"])
        v = np.array(case["v"])
        rows1, cols1 = u.shape
        rows2, cols2 = v.shape
        stdin = (
            f"mul_mat {rows1} {cols1} {' '.join(map(str, u.flatten()))} "
            f"{rows2} {cols2} {' '.join(map(str, v.flatten()))}"
        )
        cpp = run_cpp("ex07", stdin)
        expected = u @ v
        print(f"\n  Case {i + 1}: u={u.tolist()} v={v.tolist()}")
        check("mul_mat", cpp["mul_mat"], expected, verbose)


EX08_TRACE_CASES = [
    {"u": [[1.0, 0.0], [0.0, 1.0]]},
    {"u": [[2.0, -5.0, 0.0], [4.0, 3.0, 7.0], [-2.0, 3.0, 4.0]]},
    {"u": [[-2.0, -8.0, 4.0], [1.0, -23.0, 4.0], [0.0, 6.0, 4.0]]},
]


def test_ex08(verbose):
    print("\n=== Exercise 08 - Trace ===")
    for i, case in enumerate(EX08_TRACE_CASES):
        u = np.array(case["u"])
        rows, cols = u.shape
        stdin = f"{rows} {cols} {' '.join(map(str, u.flatten()))}"
        cpp = run_cpp("ex08", stdin)
        expected = np.trace(u)
        print(f"\n  Case {i + 1}: u={u.tolist()}")
        check("trace", cpp["trace"], expected, verbose)


EX09_TRANSPOSE_CASES = [
    {"u": [[1.0, 0.0], [0.0, 1.0]]},
    {"u": [[1.0, 2.0], [3.0, 4.0]]},
    {"u": [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0]]},
    {"u": [[1.0, 2.0], [3.0, 4.0], [5.0, 6.0]]},
]


def test_ex09(verbose):
    print("\n=== Exercise 09 - Transpose ===")
    for i, case in enumerate(EX09_TRANSPOSE_CASES):
        u = np.array(case["u"])
        rows, cols = u.shape
        stdin = f"{rows} {cols} {' '.join(map(str, u.flatten()))}"
        cpp = run_cpp("ex09", stdin)
        expected = u.T
        print(f"\n  Case {i + 1}: u={u.tolist()}")
        check("transpose", cpp["transpose"], expected, verbose)


EX10_ROW_ECHELON_CASES = [
    {"u": [[1.0, 0.0, 0.0], [0.0, 1.0, 0.0], [0.0, 0.0, 1.0]]},
    {"u": [[1.0, 2.0], [3.0, 4.0]]},
    {"u": [[1.0, 2.0], [2.0, 4.0]]},
    {
        "u": [
            [8.0, 5.0, -2.0, 4.0, 28.0],
            [4.0, 2.5, 20.0, 4.0, -4.0],
            [8.0, 5.0, 1.0, 4.0, 17.0],
        ]
    },
]


def rref(matrix):
    """Compute reduced row echelon form using numpy."""
    m = matrix.copy().astype(float)
    rows, cols = m.shape
    pivot_row = 0

    for col in range(cols):
        if pivot_row >= rows:
            break

        # Find pivot (partial pivoting)
        max_row = pivot_row
        for row in range(pivot_row + 1, rows):
            if abs(m[row, col]) > abs(m[max_row, col]):
                max_row = row

        if abs(m[max_row, col]) < 1e-10:
            continue

        # Swap rows
        m[[pivot_row, max_row]] = m[[max_row, pivot_row]]

        # Scale pivot row to 1
        m[pivot_row] = m[pivot_row] / m[pivot_row, col]

        # Eliminate above and below pivot
        for row in range(rows):
            if row != pivot_row:
                m[row] = m[row] - m[row, col] * m[pivot_row]

        pivot_row += 1

    return m


def test_ex10(verbose):
    print("\n=== Exercise 10 - Row Echelon Form ===")
    for i, case in enumerate(EX10_ROW_ECHELON_CASES):
        u = np.array(case["u"])
        rows, cols = u.shape
        stdin = f"{rows} {cols} {' '.join(map(str, u.flatten()))}"
        cpp = run_cpp("ex10", stdin)
        expected = rref(u)
        print(f"\n  Case {i + 1}: u={u.tolist()}")
        check("row_echelon", cpp["row_echelon"], expected, verbose)


EX11_DETERMINANT_CASES = [
    {"u": [[1.0, -1.0], [-1.0, 1.0]]},
    {"u": [[4.0, 3.0], [6.0, 3.0]]},
    {"u": [[2.0, 0.0, 0.0], [0.0, 2.0, 0.0], [0.0, 0.0, 2.0]]},
    {"u": [[8.0, 5.0, -2.0], [4.0, 7.0, 20.0], [7.0, 6.0, 1.0]]},
    {
        "u": [
            [8.0, 5.0, -2.0, 4.0],
            [4.0, 2.5, 20.0, 4.0],
            [8.0, 5.0, 1.0, 4.0],
            [28.0, -4.0, 17.0, 1.0],
        ]
    },
]


def test_ex11(verbose):
    print("\n=== Exercise 11 - Determinant ===")
    for i, case in enumerate(EX11_DETERMINANT_CASES):
        u = np.array(case["u"])
        rows, cols = u.shape
        stdin = f"{rows} {cols} {' '.join(map(str, u.flatten()))}"
        cpp = run_cpp("ex11", stdin)
        expected = np.linalg.det(u)
        print(f"\n  Case {i + 1}: u={u.tolist()}")
        check("determinant", cpp["determinant"], expected, verbose)


EX12_INVERSE_CASES = [
    {"u": [[1.0, 0.0, 0.0], [0.0, 1.0, 0.0], [0.0, 0.0, 1.0]]},
    {"u": [[2.0, 0.0, 0.0], [0.0, 2.0, 0.0], [0.0, 0.0, 2.0]]},
    {"u": [[8.0, 5.0, -2.0], [4.0, 7.0, 20.0], [7.0, 6.0, 1.0]]},
    {"u": [[0.0, 1.0], [1.0, 0.0]]},  # needs a row swap
    {"u": [[2.0, 7.0, 1.0, 8.0], [2.0, 8.0, 1.0, 8.0], [2.0, 8.0, 4.0, 5.0], [9.0, 0.0, 4.0, 5.0]]},
    {"u": [[1.0, 2.0], [2.0, 4.0]]},  # singular
    {"u": [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0], [7.0, 8.0, 9.0]]},  # singular
]


def test_ex12(verbose):
    print("\n=== Exercise 12 - Inverse ===")
    for i, case in enumerate(EX12_INVERSE_CASES):
        u = np.array(case["u"])
        rows, cols = u.shape
        stdin = f"{rows} {cols} {' '.join(map(str, u.flatten()))}"
        cpp = run_cpp("ex12", stdin)
        print(f"\n  Case {i + 1}: u={u.tolist()}")
        singular = abs(np.linalg.det(u)) < 1e-9
        if singular:
            check("singular", "singular" in cpp, True, verbose)
        else:
            check("inverse", cpp["inverse"], np.linalg.inv(u), verbose)


EX13_RANK_CASES = [
    {"u": [[1.0, 0.0, 0.0], [0.0, 1.0, 0.0], [0.0, 0.0, 1.0]]},
    {"u": [[1.0, 2.0, 0.0, 0.0], [2.0, 4.0, 0.0, 0.0], [-1.0, 2.0, 1.0, 1.0]]},
    {"u": [[8.0, 5.0, -2.0], [4.0, 7.0, 20.0], [7.0, 6.0, 1.0], [21.0, 18.0, 7.0]]},
    {"u": [[1.0, 2.0, 3.0], [4.0, 5.0, 6.0], [7.0, 8.0, 9.0]]},
    {"u": [[0.0, 0.0], [0.0, 0.0]]},
    {"u": [[1.0, 2.0, 3.0, 4.0]]},
]


def test_ex13(verbose):
    print("\n=== Exercise 13 - Rank ===")
    for i, case in enumerate(EX13_RANK_CASES):
        u = np.array(case["u"])
        rows, cols = u.shape
        stdin = f"{rows} {cols} {' '.join(map(str, u.flatten()))}"
        cpp = run_cpp("ex13", stdin)
        print(f"\n  Case {i + 1}: u={u.tolist()}")
        check("rank", cpp["rank"], np.linalg.matrix_rank(u), verbose)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("-v", "--verbose", action="store_true", help="Show values")
    parser.add_argument("--ex", nargs="+", default=["ex00"], help="Exercises to run")
    args = parser.parse_args()

    if "ex00" in args.ex:
        test_ex00(args.verbose)
    if "ex01" in args.ex:
        test_ex01(args.verbose)
    if "ex02" in args.ex:
        test_ex02(args.verbose)
    if "ex03" in args.ex:
        test_ex03(args.verbose)
    if "ex04" in args.ex:
        test_ex04(args.verbose)
    if "ex05" in args.ex:
        test_ex05(args.verbose)
    if "ex06" in args.ex:
        test_ex06(args.verbose)
    if "ex07" in args.ex:
        test_ex07(args.verbose)
    if "ex08" in args.ex:
        test_ex08(args.verbose)
    if "ex09" in args.ex:
        test_ex09(args.verbose)
    if "ex10" in args.ex:
        test_ex10(args.verbose)
    if "ex11" in args.ex:
        test_ex11(args.verbose)
    if "ex12" in args.ex:
        test_ex12(args.verbose)
    if "ex13" in args.ex:
        test_ex13(args.verbose)
