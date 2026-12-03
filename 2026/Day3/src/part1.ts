//2026 Day 3 Part 1
import {AocLib} from "./aocLib";

function countSquares(grid: string[][], x: number, y: number): number {
    if (grid[y]?.[x] !== "#") return 0;
    let count = 0;
    const maxSize = Math.min(grid[0].length - x, grid.length - y);

    for (let s = 1; s < maxSize; s++) {
        if (
            grid[y][x + s] === "#" &&
            grid[y + s][x] === "#" &&
            grid[y + s][x + s] === "#"
        ) {
            count++;
        }
    }
    return count;
}

async function main() {
    const lines = await AocLib.readFile('input.txt');
    if (lines) {
        let sum = 0;
        const map: string[][] = [];
        for (const line of lines) {
            map.push(line.split(''));
        }
        for (let x = 0; x < map[0].length; x++) {
            for (let y = 0; y < map.length; y++) {
                sum += countSquares(map, x, y);
            }
        }
        console.log(`Part 1 Sum: ${sum}`);
    }
}

main();