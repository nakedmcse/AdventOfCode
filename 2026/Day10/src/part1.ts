//2026 Day 10 Part 1
import {AocLib} from "./aocLib";

type point = {x:number, y:number};
type state = {x:number, y:number, steps:number};

function findChar(grid: string[][], char: string): point[] {
    const points: point[] = [];
    for (let y = 0; y < grid.length; y++) {
        for (let x = 0; x < grid[y].length; x++) {
            if (grid[y][x] == char) points.push({x: x, y: y});
        }
    }
    return points;
}

function bfs(grid: string[][], start: point): number {
    const dirs: point[] = [
        {x: 0, y: -1}, {x: 1, y: 0},
        {x: 0, y: 1}, {x: -1, y: 0}
    ];
    const visited = grid.map(row => row.map(() => false));
    const queue: state[] = [{...start, steps: 0}];
    visited[start.y][start.x] = true;

    let head = 0;
    while (head < queue.length) {
        const current = queue[head++];
        if (grid[current.y][current.x] === "S") return current.steps;

        for (const dir of dirs) {
            const x = current.x + dir.x;
            const y = current.y + dir.y;
            if (grid[y][x] === "#" || visited[y][x]) continue;
            visited[y][x] = true;
            queue.push({x: x, y: y, steps: current.steps + 1});
        }
    }
    return -1;
}

async function main() {
    const lines = await AocLib.readFile('input.txt');
    if (lines) {
        let sum = 1;  // this is a factor so 1 instead of 0
        const areas: string[][][] = [[]];
        let area = 0;
        for (const line of lines) {
            if (line === "") {
                area++;
                areas.push([]);
                continue;
            }
            areas[area].push(line.split(''));
        }

        for (const grid of areas) {
            if (grid.length === 0) continue;
            const starts = findChar(grid, "@");
            let areaSum = 0;
            for (const start of starts) {
                areaSum += bfs(grid, start);
            }
            sum *= areaSum;
        }

        console.log(`Part 1 Sum: ${sum}`);
    }
}

main();