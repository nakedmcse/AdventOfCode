//2026 Day 2 Part 1
import {AocLib} from "./aocLib";

async function main() {
    const lines = await AocLib.readFile('input.txt');
    const movement = "roygbv";
    if (lines) {
        let sum = 0;
        let index = 0;
        for (const char of lines[0].split('')) {
            const nextIndex = movement.indexOf(char);
            if (nextIndex === index) sum += 6;
            else if (nextIndex > index) {
                sum += (nextIndex - index);
            }
            else {
                sum += (6-index) + nextIndex;
            }
            index = nextIndex;
        }
        console.log(`Part 1 Sum: ${sum}`);
    }
}

main();