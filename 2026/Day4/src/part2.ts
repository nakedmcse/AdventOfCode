//2026 Day 4 Part 2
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
        const bigcode = lines.join('');
        let sum = reconstuctCodeCost(bigcode);
        console.log(`Part 2 Sum: ${sum}`);
    }
}

main();