//2026 Day 1 Part 2
import {AocLib} from "./aocLib";

async function main() {
    const lines = await AocLib.readFile('input.txt');
    if (lines) {
        const numberMap: Map<number,number> = new Map();
        for (const line of lines) {
            const num = parseInt(line,10);
            if (numberMap.has(num)) {
                let count = numberMap.get(num)!;
                numberMap.set(num, count+1);
            } else {
                numberMap.set(num, 1);
            }
        }
        const sortedMap = [...numberMap.entries()].sort((a, b) => a[1] - b[1]);
        console.log(`Part 2 Val: ${sortedMap[0][0] * sortedMap[1][0] * sortedMap[2][0]}`);
    }
}

main();