//2026 Day 3 Part 2
import {AocLib} from "./aocLib";

function countSquares(grid: string[][], x: number, y: number): number {
    if (grid[y]?.[x] !== "#") return 0;
    let count = 0;

    for (let dx = 1; dx < grid[0].length - x; dx++) {
        for (let dy = 0; dy < grid.length - y - dx; dy++) {
            if (
                grid[y + dy]?.[x + dx] === "#" &&
                grid[y + dx]?.[x - dy] === "#" &&
                grid[y + dy + dx]?.[x + dx - dy] === "#"
            ) {
                count++;
            }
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
        console.log(`Part 2 Sum: ${sum}`);
    }
}

main();