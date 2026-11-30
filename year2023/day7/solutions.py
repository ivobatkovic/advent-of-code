#!/usr/bin/env python3
import argparse
import pytest
import time

from collections import defaultdict




def transform_input(input_):
    output = []
    for line in input_.splitlines():
        card, val = line.split()
        output.append((card,int(val)))
    return output


def read_input(file_name):
    with open(file_name, "r") as f:
        return f.read()

def card_to_dict(card):
    output = defaultdict(lambda:0)
    for char in card:
        output[char] += 1
    return output


def encode_part_one(card):
    weights = {char: idx for idx ,char in enumerate("23456789TJQKA")}
    value = 0
    for char in card:
        value = (value << 4) | weights[char]
    return value

def rank_card(card):

    di = card_to_dict(card)
    max_val = max(di.values())
    min_val = min(di.values())

    if max_val == 5:
        return 6 
    if max_val == 4:
        return 5
    if max_val == 3 and min_val == 2:
        return 4
    if max_val == 3:
        return 3
    if max_val == 2 and len(di) == 3:
        return 2
    if max_val == 2:
        return 1
    return 0


def solve_part1(input_):
    output = [((rank_card(card), encode_part_one(card)), value) for card, value in transform_input(input_)]
    output.sort(key=lambda x: x[0])
    return sum( (i+1) * value for i, (_,value) in enumerate(output))

def encode_part_two(card):
    weights = {char: idx for idx ,char in enumerate("J23456789TQKA")}
    value = 0
    for char in card:
        value = (value << 4) | weights[char]
    return value

def rank_card_part_two(card):

    di = card_to_dict(card)
    di.pop("J",None)

    if not di:
        return 6

    best_card = max(di,key=di.get)
    return rank_card(card.replace("J",best_card))


def solve_part2(input_):
    output = [((rank_card_part_two(card), encode_part_two(card)), value) for card, value in transform_input(input_)]
    output.sort(key=lambda x: x[0])
    return sum( (i+1) * value for i, (_,value) in enumerate(output))


def parse_args():
    parser = argparse.ArgumentParser(description="Solution to 2023 day 7")
    parser.add_argument(
        "file_name",
        type=str,
        default="year2023/day7/data/input.txt",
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
    "input1, output1", [("year2023/day7/data/test_input0.txt", 6440)]
)
def testPart1(input1, output1):
    assert solve_part1(read_input(input1)) == output1


@pytest.mark.parametrize(
    "input2, output2", [("year2023/day7/data/test_input0.txt", 5905)]
)
def testPart2(input2, output2):
    assert solve_part2(read_input(input2)) == output2
