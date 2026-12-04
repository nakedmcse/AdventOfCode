# 2026 AoC Day 4
def is_same(a: str, b: str) -> bool:
    l = min(len(a), len(b))
    for i in range(l):
        if a[i] != '?' and b[i] != '?' and a[i] != b[i]: return False
    return True

def shortest_prefix(s: str) -> int:
    for i in range(1, len(s)):
        chunks = [s[x:x+i] for x in range(0, len(s), i)]
        prefix_list = list(set(chunks))
        if len(prefix_list) == 1: return i
        valid = True
        for j in range(len(prefix_list)):
            for k in range(j+1, len(prefix_list)):
                if not is_same(prefix_list[j], prefix_list[k]):
                    valid = False
                    break
            if not valid: break
        if valid: return i
    return len(s)

with open('../input.txt','r') as file: input_data = file.read().splitlines()
part1 = 0
part2 = 0
for line in input_data:
    part1 += shortest_prefix(line)
part2 = shortest_prefix(''.join(input_data))
print(f"Part 1 cost: {part1}, Part 2 cost: {part2}")