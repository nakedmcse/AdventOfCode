# 2026 AoC Day 1
with open('../input.txt','r') as file: input_data = file.read().splitlines()
map = {}
for line in input_data: map[int(line)] = map.get(int(line), 0) + 1
sorted_map = sorted(map.items(), key=lambda x: x[1], reverse=True)
print(f"Part 1: {sorted_map[0][0] * sorted_map[1][0] * sorted_map[2][0]} Part 2: {sorted_map[-1][0] * sorted_map[-2][0] * sorted_map[-3][0]}")