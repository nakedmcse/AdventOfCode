//2026 Day 9 Part 2
import {AocLib} from "./aocLib";

const N = 1;
const E = 2;
const S = 4;
const W = 8;

const pieces = new Map<string, number>([
    ["|", N | S],
    ["-", E | W],
    ["F", S | E],
    ["7", S | W],
    ["L", N | E],
    ["J", N | W],
    ["#", 0]
]);

const directions = [
    { dx: 0, dy: -1, dir: N, opposite: S },
    { dx: 1, dy: 0, dir: E, opposite: W },
    { dx: 0, dy: 1, dir: S, opposite: N },
    { dx: -1, dy: 0, dir: W, opposite: E }
];

const tracecosts = new Map<string, number>([
    ["|",2],
    ["-",3],
    ["F",5],
    ["7",7],
    ["L",11],
    ["J",13]
]);

function propagate(possible: string[][][]): boolean {
    const height = possible.length;
    const width = possible[0].length;

    let changed = true;

    while (changed) {
        changed = false;

        for (let y = 0; y < height; y++) {
            for (let x = 0; x < width; x++) {
                const current = possible[y][x];

                const valid = current.filter(piece => {
                    const mask = pieces.get(piece)!;
                    return directions.every(d => {
                        const nx = x + d.dx;
                        const ny = y + d.dy;
                        const connects = (mask & d.dir) !== 0;

                        // Cannot connect outside the grid
                        if (nx < 0 || nx >= width ||
                            ny < 0 || ny >= height) {
                            return !connects;
                        }

                        // At least one possible neighbour must agree with this connection
                        return possible[ny][nx].some(neighbour => {
                            const nm = pieces.get(neighbour)!;
                            return connects ===
                                ((nm & d.opposite) !== 0);
                        });
                    });
                });

                // Contradiction - abandon this branch
                if (valid.length === 0) return false;

                if (valid.length < current.length) {
                    possible[y][x] = valid;
                    changed = true;
                }
            }
        }
    }

    return true;
}

function hasPrematureLoop(possible: string[][][]): boolean {
    const height = possible.length;
    const width = possible[0].length;

    const total = possible.flat().filter(c => c[0] !== "#").length;
    const visited = new Set<number>();

    for (let y = 0; y < height; y++) {
        for (let x = 0; x < width; x++) {
            const cell = possible[y][x];

            if (cell.length !== 1 || cell[0] === "#") continue;
            if (visited.has(y * width + x)) continue;

            const stack: {x: number, y: number}[] = [{x, y}];

            let count = 0;
            let closed = true;

            while (stack.length > 0) {
                const {x, y} = stack.pop()!;
                const id = y * width + x;

                if (visited.has(id)) continue;
                visited.add(id);
                count++;

                const mask = pieces.get(possible[y][x][0])!;

                for (const d of directions) {
                    if (!(mask & d.dir)) continue;
                    const nx = x + d.dx;
                    const ny = y + d.dy;
                    if (possible[ny][nx].length !== 1) {
                        closed = false;
                        continue;
                    }
                    stack.push({x: nx, y: ny});
                }
            }
            if (closed && count < total) return true;
        }
    }
    return false;
}

function isSingleLoop(grid: string[][]): boolean {
    const height = grid.length;
    const width = grid[0].length;
    const total = grid.flat().filter(c => c !== "#").length;

    const visited = new Set<number>();
    const stack: {x: number, y: number}[] = [];

    // Find the first non-obstructed tile
    for (let y = 0; y < height; y++) {
        const x = grid[y].findIndex(c => c !== "#");
        if (x !== -1) {
            stack.push({x, y});
            break;
        }
    }

    // Traverse all connected tiles
    while (stack.length > 0) {
        const {x, y} = stack.pop()!;
        const id = y * width + x;

        if (visited.has(id)) continue;
        visited.add(id);
        const mask = pieces.get(grid[y][x])!;
        for (const d of directions) {
            if (mask & d.dir) {
                stack.push({
                    x: x + d.dx,
                    y: y + d.dy
                });
            }
        }
    }

    // All non-obstructed tiles must belong to the same loop
    return total > 0 && visited.size === total;
}

function solve(possible: string[][][]): string[][] | null {
    if (!propagate(possible)) return null;
    if (hasPrematureLoop(possible)) return null;

    let bx = -1;
    let by = -1;
    let best = Infinity;

    // Find the unresolved tile with the fewest possibilities
    for (let y = 0; y < possible.length; y++) {
        for (let x = 0; x < possible[y].length; x++) {
            const count = possible[y][x].length;

            if (count > 1 && count < best) {
                best = count;
                bx = x;
                by = y;
            }
        }
    }

    // All tiles have been resolved
    if (bx === -1) {
        const grid = possible.map(row =>
            row.map(cell => cell[0])
        );

        return isSingleLoop(grid) ? grid : null;
    }

    // Try each remaining possibility for the selected tile
    for (const piece of possible[by][bx]) {
        const copy = possible.map(row =>
            row.map(cell => [...cell])
        );

        copy[by][bx] = [piece];
        const result = solve(copy);
        if (result !== null) return result;
    }

    // None produced a valid loop
    return null;
}

function reconstruct(grid: string[][]): string[][] {
    const possible = grid.map(row => row.map(c =>
        c === "."
            ? ["|", "-", "F", "7", "L", "J"]
            : [c]
    ));

    const result = solve(possible);
    if (result === null) throw new Error("No valid single loop found");
    return result;
}

function cellCost(grid:string[][], x: number, y: number): number {
    if (grid[y][x] === '.' || grid[y][x] === "#") return 0;
    const cost = tracecosts.get(grid[y][x]) ?? 0;
    const mult = 1 + y + (x * 1000);
    return cost * mult;
}

async function main() {
    const lines = await AocLib.readFile('input.txt');

    if (lines) {
        let sum = 0;
        const grid: string[][] = [];

        for (const line of lines) {
            grid.push(line.split(''));
        }

        const reconstgrid = reconstruct(grid);
        //console.log(reconstgrid.map(row => row.join("")).join("\n"));

        for (let y = 0; y < grid.length; y++) {
            for (let x = 0; x < grid[y].length; x++) {
                sum += cellCost(reconstgrid,x,y);
            }
        }

        console.log(`Part 2 Sum: ${sum}`);
    }
}

main();