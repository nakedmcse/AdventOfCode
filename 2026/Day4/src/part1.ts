//2026 Day 4 Part 1
import {AocLib} from "./aocLib";

function reconstuctCodeCost(code: string): number {
    for (let cost = 1; cost <= code.length; cost++) {
        const pattern: string[] = Array(cost).fill('?');
        let valid = true;

        for (let i = 0; i < code.length; i++) {
            if (code[i] === '?') continue;
            const pos = i % cost;
            if (pattern[pos] !== '?' && pattern[pos] !== code[i]) {
                valid = false;
                break;
            }
            pattern[pos] = code[i];
        }
        if (valid) return cost;
    }
    return 1;
}

async function main() {
    const lines = await AocLib.readFile('input.txt');
    if (lines) {
        let sum = 0;
        for (const line of lines) {
            sum += reconstuctCodeCost(line);
        }
        console.log(`Part 1 Sum: ${sum}`);
    }
}

main();