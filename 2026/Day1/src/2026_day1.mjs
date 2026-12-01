// 2026 AoC Day 1
import fs from 'fs/promises';
fs.readFile('../input.txt', 'utf8').then(data => {
    const map = {};
    data.split('\n').forEach(line => { map[parseInt(line, 10)] = (map[parseInt(line, 10)] ?? 0) + 1 });
    const smap = [...Object.entries(map)].sort((a, b) => b[1] - a[1]);
    const len = smap.length;
    console.log(`Part 1: ${smap[0][0] * smap[1][0] * smap[2][0]} Part 2: ${smap[len-1][0] * smap[len-2][0] * smap[len-3][0]}`);
})