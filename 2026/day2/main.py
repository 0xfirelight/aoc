
WAYPOINTS = 'roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv'

PT1_EXPECTED = 3228
PT2_EXPECTED = 5443

INSTRUCTION_PRIORITY_LIST = ['r', 'v', 'b', 'g', 'y', 'o']

INPUT_FILE = 'input'

def distance_travelled(program: list[str]) -> int:
    pos = 0
    distance = 0
    while program:
        target = program.pop()
        pos += 1
        distance += 1

        if pos >= len(WAYPOINTS):
            pos = 0

        while target != WAYPOINTS[pos]:
            distance += 1
            pos += 1
            if pos >= len(WAYPOINTS):
                pos = 0

    return distance


def optimize_program(program: list[str]) -> list[str]:
    counter = {}
    while program:
        op = program.pop()
        counter[op] = counter.get(op, 0) + 1

    ops = []
    for instruction in INSTRUCTION_PRIORITY_LIST:
        if instruction in counter:
            for _ in range(counter[instruction]):
                ops.append(instruction)

    ops.reverse()
    return ops


with open(INPUT_FILE, "r") as file:
    program = list(file.read().strip())
    program.reverse()

    optimized = optimize_program(program)
    distance = distance_travelled(optimized)

    print('distance travelled:', distance)
    # assert distance == PT1_EXPECTED, 'distance is wrong'
    assert distance == PT2_EXPECTED, 'distance is wrong'


