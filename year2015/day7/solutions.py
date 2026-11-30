#!/usr/bin/env python3
import argparse
import pytest
import time


def transform_input(input_):

    mapping = {}
    for line in input_.splitlines():
        tokens = line.split()
        mapping[tokens[-1]] = tokens[0:-2]
    return mapping


def read_input(file_name):
    with open(file_name, "r") as f:
        return f.read()


def compute(key, mapping, values):

    if key.isdigit():
        return int(key)

    if key in values:
        return values[key]

    operands = mapping[key]
    op_size = len(operands)

    if op_size == 1:  # x -> key
        result = compute(operands[0], mapping, values)
    elif op_size == 2:  # NOT x -> key
        result = ~compute(operands[-1], mapping, values)
    else:  # x [AND|OR|LSHIFT|RSHIFT] y -> key
        op = operands[1]
        a = compute(operands[0], mapping, values)
        b = compute(operands[-1], mapping, values)
        if op == "AND":
            result = a & b
        elif op == "OR":
            result = a | b
        elif op == "LSHIFT":
            result = a << b
        elif op == "RSHIFT":
            result = a >> b

    values[key] = result & 0xFFFF

    return values[key]


def solve_part1(input_, key="a"):
    mapping = transform_input(input_)

    return compute(key, mapping, {})


def solve_part2(input_):
    mapping = transform_input(input_)

    value = {"b": compute("a", mapping, {})}
    return compute("a", mapping, value)


def parse_args():
    parser = argparse.ArgumentParser(description="Solution to 2015 day 7")
    parser.add_argument(
        "file_name",
        type=str,
        default="year2015/day7/data/input.txt",
        nargs="?",
        help="Path to data file",
    )
    return parser.parse_args()


def main():
    parser = parse_args()
    input_ = read_input(parser.file_name)

    t0 = time.time()
    part1 = solve_part1(input_)
    time_part1 = round((time.time() - t0) * 1e3)
    print(f"Solution to part one: {part1} (time taken {time_part1:.2f}[ms])")

    t0 = time.time()
    part2 = solve_part2(input_)
    time_part2 = round((time.time() - t0) * 1e3)
    print(f"Solution to part two: {part2} (time taken {time_part2:.2f}[ms])")


if __name__ == "__main__":
    main()


@pytest.mark.parametrize(
    "input1, output1",
    [
        (
            "year2015/day7/data/test_input0.txt",
            [
                ("d", 72),
                ("e", 507),
                ("f", 492),
                ("g", 114),
                ("h", 65412),
                ("i", 65079),
                ("x", 123),
                ("y", 456),
            ],
        )
    ],
)
def testPart1(input1, output1):
    for key, val in output1:
        assert solve_part1(read_input(input1), key=key) == val
