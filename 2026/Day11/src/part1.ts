//2026 Day 11 Part 1
import {AocLib} from "./aocLib";

async function main() {
    const lines = await AocLib.readFile('input.txt');
    if (lines) {
        let acc = 2026;
        for (const line of lines) {
            const splitline = line.split(' if ');
            if (splitline.length === 1) {
                eval(splitline[0]);
                continue;
            }
            eval(`if(${splitline[1]}) ${splitline[0]}`);
        }
        console.log(`Part 1 Sum: ${acc}`);
    }
}

main();