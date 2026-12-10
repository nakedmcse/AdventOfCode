//2026 Day 10 Part 2
import {AocLib} from "./aocLib";

type point = {x:number, y:number};
type state = {positions:number[], steps:number, priority:number};

class MinHeap {
    private heap: state[] = [];

    public get length(): number {
        return this.heap.length;
    }

    private less(a: state, b: state): boolean {
        if (a.priority !== b.priority) return a.priority < b.priority;
        return a.steps > b.steps;
    }

    public push(value: state) {
        let i = this.heap.length;
        this.heap.push(value);
        while (i > 0) {
            const parent = Math.floor((i - 1) / 2);
            if (!this.less(this.heap[i], this.heap[parent])) break;
            [this.heap[i], this.heap[parent]] = [this.heap[parent], this.heap[i]];
            i = parent;
        }
    }

    public pop(): state {
        const result = this.heap[0];
        const last = this.heap.pop()!;
        if (this.heap.length === 0) return result;

        this.heap[0] = last;
        let i = 0;
        while (true) {
            const left = i * 2 + 1;
            const right = left + 1;
            let smallest = i;

            if (left < this.heap.length && this.less(this.heap[left], this.heap[smallest])) smallest = left;
            if (right < this.heap.length && this.less(this.heap[right], this.heap[smallest])) smallest = right;
            if (smallest === i) break;

            [this.heap[i], this.heap[smallest]] = [this.heap[smallest], this.heap[i]];
            i = smallest;
        }
        return result;
    }
}

function findChar(grid: string[][], char: string): point[] {
    const points: point[] = [];
    for (let y = 0; y < grid.length; y++) {
        for (let x = 0; x < grid[y].length; x++) {
            if (grid[y][x] == char) points.push({x: x, y: y});
        }
    }
    return points;
}

function buildMoves(grid: string[][]): number[][] {
    const width = grid[0].length;
    const height = grid.length;
    const moves: number[][] = Array.from({length: width * height}, () => []);
    const dirs: point[] = [
        {x: 0, y: -1}, {x: 1, y: 0},
        {x: 0, y: 1}, {x: -1, y: 0}
    ];

    for (let y = 0; y < height; y++) {
        for (let x = 0; x < width; x++) {
            if (grid[y][x] === "#") continue;
            const pos = y * width + x;
            for (const dir of dirs) {
                const nx = x + dir.x;
                const ny = y + dir.y;
                moves[pos].push(grid[ny][nx] === "#" ? pos : ny * width + nx);
            }
        }
    }
    return moves;
}

function buildDistances(grid: string[][], moves: number[][]): number[] {
    const width = grid[0].length;
    const distances: number[] = Array(moves.length).fill(Infinity);
    const queue = findChar(grid, "S").map(p => p.y * width + p.x);

    for (const pos of queue) distances[pos] = 0;

    let head = 0;
    while (head < queue.length) {
        const pos = queue[head++];
        for (const next of moves[pos]) {
            if (distances[next] !== Infinity) continue;
            distances[next] = distances[pos] + 1;
            queue.push(next);
        }
    }
    return distances;
}

function stateKey(positions: number[], base: bigint): bigint {
    let key = 0n;
    for (const pos of positions) key = key * base + BigInt(pos);
    return key;
}

function heuristic(positions: number[], distances: number[]): number {
    let max = 0;
    for (const pos of positions) max = Math.max(max, distances[pos]);
    return max;
}

function bfs(grid: string[][], starts: point[]): number {
    const width = grid[0].length;
    const moves = buildMoves(grid);
    const distances = buildDistances(grid, moves);
    const base = BigInt(moves.length);
    const positions = starts.map(p => p.y * width + p.x);

    const visited = new Map<bigint, number>();
    const queue = new MinHeap();

    queue.push({
        positions: positions,
        steps: 0,
        priority: heuristic(positions, distances)
    });
    visited.set(stateKey(positions, base), 0);

    while (queue.length > 0) {
        const current = queue.pop();
        const currentKey = stateKey(current.positions, base);
        if (current.steps > visited.get(currentKey)!) continue;
        if (current.positions.every(p => distances[p] === 0)) return current.steps;

        for (let dir = 0; dir < 4; dir++) {
            const positions = current.positions.map(p => moves[p][dir]);
            const key = stateKey(positions, base);
            const steps = current.steps + 1;

            if (visited.has(key) && visited.get(key)! <= steps) continue;

            visited.set(key, steps);
            queue.push({
                positions: positions,
                steps: steps,
                priority: steps + heuristic(positions, distances)
            });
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
            const cost = bfs(grid, starts);
            sum *= cost;
        }

        console.log(`Part 2 Sum: ${sum}`);
    }
}

main();