//2026 Day 9 Part 1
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

function reconstruct(grid: string[][]): string[][] {
    const height = grid.length;
    const width = grid[0].length;

    const possible = grid.map(row => row.map(c =>
        c === "."
            ? ["|", "-", "F", "7", "L", "J"]
            : [c]
    ));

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
                        if (nx < 0 || nx >= width || ny < 0 || ny >= height) {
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

                if (valid.length === 0) throw new Error(`Contradiction at ${x},${y}`);
                if (valid.length < current.length) {
                    possible[y][x] = valid;
                    changed = true;
                }
            }
        }
    }

    return possible.map(row => row.map(cell =>
        cell.length === 1 ? cell[0] : "."
    ));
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
        console.log(`Part 1 Sum: ${sum}`);
    }
}

main();