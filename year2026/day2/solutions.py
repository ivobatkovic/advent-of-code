#!/usr/bin/env python3
import argparse
import pytest
import time


def transform_input(input_):
    return input_.strip()


def read_input(file_name):
    with open(file_name, "r") as f:
        return f.read()


def travel(program):

    encoding = {
        'r' : 0, 'o' : 1, 'y': 2, 'g': 3, 'b' : 4, 'v' : 5
    }
    pos, dist = 0, 0

    for char in program:
        dst = encoding[char]
        dist += dst - pos if dst > pos else dst + (5 - pos) + 1
        pos = dst

    return dist


def solve_part1(input_):
    return travel(transform_input(input_))


def solve_part2(input_):
    order = "rvbgyo"
    program = "".join(sorted(transform_input(input_),key=order.index))
    return travel(program)


def parse_args():
    parser = argparse.ArgumentParser(description="Solution to 2026 day 2")
    parser.add_argument(
        "file_name",
        type=str,
        default="year2026/day2/data/input.txt",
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
    "input1, output1", [
        ("year2026/day2/data/test_input0.txt", 16),
        ("year2026/day2/data/test_input1.txt", 11),
        ("year2026/day2/data/test_input2.txt", 30),
        ("year2026/day2/data/test_input3.txt", 35),
        ]
)
def testPart1(input1, output1):
    assert solve_part1(read_input(input1)) == output1


@pytest.mark.parametrize(
    "input2, output2", [
        ("year2026/day2/data/test_input4.txt", 33),
        ("year2026/day2/data/test_input5.txt", 55),
        ("year2026/day2/data/test_input6.txt", 103),
        ]
)
def testPart2(input2, output2):
    assert solve_part2(read_input(input2)) == output2
