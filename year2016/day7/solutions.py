#!/usr/bin/env python3
import argparse
import re
import pytest
import time


def transform_input(input_):

    output = []
    regex = re.compile(r"\[([^\]]+)\]|([^\[\]]+)")
    for line in input_.splitlines():
        ips, hypernets = [], []
        for match in regex.findall(line):
            if match[0]:
                hypernets.append(match[0])
            if match[1]:
                ips.append(match[1])
        output.append((ips, hypernets))

    return output


def read_input(file_name):
    with open(file_name, "r") as f:
        return f.read()


def is_tls(ips, hypernets):
    regex = re.compile(r"(.)((?!\1).)\2\1")

    for hypernet in hypernets:
        if regex.findall(hypernet):
            return False

    for ip in ips:
        if regex.findall(ip):
            return True

    return False


def solve_part1(input_):
    inp = transform_input(input_)

    return sum([is_tls(ips, hypernets) for ips, hypernets in inp])


def is_ssl(ips, hypernets):

    aba = set()

    regex = re.compile(r"(?=(.)(.)\1)")
    for ip in ips:
        vals = ["".join(val) for val in regex.findall(ip)]
        if vals:
            aba.update(vals)

    for hypernet in hypernets:
        vals = ["".join(val[::-1]) for val in regex.findall(hypernet)]

        for val in vals:
            if val in aba:
                return True
    return False


def solve_part2(input_):
    inp = transform_input(input_)

    return sum([is_ssl(ips, hypernets) for ips, hypernets in inp])


def parse_args():
    parser = argparse.ArgumentParser(description="Solution to 2016 day 7")
    parser.add_argument(
        "file_name",
        type=str,
        default="year2016/day7/data/input.txt",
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
    "input1, output1", [("year2016/day7/data/test_input0.txt", 2)]
)
def testPart1(input1, output1):
    assert solve_part1(read_input(input1)) == output1


@pytest.mark.parametrize(
    "input2, output2", [("year2016/day7/data/test_input1.txt", 3)]
)
def testPart2(input2, output2):
    assert solve_part2(read_input(input2)) == output2
