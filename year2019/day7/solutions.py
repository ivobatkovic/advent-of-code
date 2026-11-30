#!/usr/bin/env python3
import argparse
import itertools
import pytest
import time


from year2019.day5.solutions import Intcode


def transform_input(input_):
    output = []
    for line in input_.splitlines():
        output.append(list(map(int, line.split(","))))
    return output


def read_input(file_name):
    with open(file_name, "r") as f:
        return f.read()


def get_maximum_thrust(program, permutations):

    max_thrust = 0
    for permutation in permutations:
        intcodes = [Intcode(program, input_list=[x]) for x in permutation]
        thrust = 0
        for intcode in intcodes:
            _, thrust = intcode(input_list=[thrust])
            # intcode.reset()

        max_thrust = max(max_thrust, thrust)
    return max_thrust


def solve_part1(input_):
    inp = transform_input(input_)

    permutations = list(itertools.permutations([0, 1, 2, 3, 4]))
    return sum([get_maximum_thrust(program, permutations) for program in inp])


def get_maximum_feedback_thrust(program, permutations):

    max_thrust = 0
    for permutation in permutations:
        intcodes = [Intcode(program, input_list=[i]) for i in permutation]
        terminated, thrust = False, 0
        while not terminated:
            for intcode in intcodes:
                terminated, thrust = intcode(input_list=[thrust])
        max_thrust = max(max_thrust, thrust)
    return max_thrust


def solve_part2(input_):
    inp = transform_input(input_)

    permutations = list(itertools.permutations([5, 6, 7, 8, 9]))

    return sum(
        [get_maximum_feedback_thrust(program, permutations) for program in inp]
    )


def parse_args():
    parser = argparse.ArgumentParser(description="Solution to 2019 day 7")
    parser.add_argument(
        "file_name",
        type=str,
        default="year2019/day7/data/input.txt",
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
    [("year2019/day7/data/test_input0.txt", 43210 + 54321 + 65210)],
)
def testPart1(input1, output1):
    assert solve_part1(read_input(input1)) == output1


@pytest.mark.parametrize(
    "input2, output2",
    [("year2019/day7/data/test_input1.txt", 139629729 + 18216)],
)
def testPart2(input2, output2):
    assert solve_part2(read_input(input2)) == output2
