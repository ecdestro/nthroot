import math
import sys


def is_even_int(val: float) -> bool:
    return math.isfinite(val) and val.is_integer() and (int(val) % 2 == 0)


def is_odd_int(val: float) -> bool:
    return math.isfinite(val) and val.is_integer() and (int(val) % 2 != 0)


def nth_root(radicand: float, index: float) -> float:
    if not (math.isfinite(radicand) and math.isfinite(index)):
        raise ValueError("Radicand and index must be finite numbers.")
    if index == 0.0:
        raise ValueError("Root index cannot be zero.")
    if radicand < 0.0 and is_even_int(index):
        raise ValueError("Even root of a negative number is not real.")

    if radicand < 0.0 and is_odd_int(index):
        result = -((-radicand) ** (1.0 / index))
    else:
        result = radicand ** (1.0 / index)

    if not math.isfinite(result):
        raise OverflowError("Result overflowed finite floating-point range.")

    # Avoid -0.00000 when rounding near zero
    if round(result, 5) == 0.0:
        return 0.0
    return result


def main(argv: list[str]) -> int:
    if len(argv) != 3:
        print(f"Usage: {argv[0]} <radicand> <index>", file=sys.stderr)
        return 1

    try:
        radicand = float(argv[1])
        index = float(argv[2])
        root = nth_root(radicand, index)
    except ValueError as exc:
        print(f"Error: {exc}", file=sys.stderr)
        return 1
    except (ArithmeticError, OverflowError) as exc:
        print(f"Math error: {exc}", file=sys.stderr)
        return 1

    print(f"{index:.5f} root of {radicand:.5f} is {root:.5f}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))