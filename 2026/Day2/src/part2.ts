//2026 Day 2 Part 2
import {AocLib} from "./aocLib";

function rearrange(line: string, prefs: Map<string, string>): string {
    const newstring: string[] = [];
    const remaining: string[] = line.split('');
    let current = "r";
    for (let i = 0; i < line.length; i++) {
        if (remaining.indexOf(current) !== -1) {
            const ri = remaining.indexOf(current);
            newstring.push(current);
            remaining.splice(ri, 1);
            continue;
        }
        for (const p of prefs.get(current)!) {
            if (remaining.indexOf(p) !== -1) {
                const rip = remaining.indexOf(p);
                newstring.push(p);
                remaining.splice(rip, 1);
                current = p;
                break;
            }
        }
    }
    return newstring.join("");
}

async function main() {
    const lines = await AocLib.readFile('input.txt');
    const movement = "roygbv";
    const preferences = new Map<string, string>([
        ["r","vbgyo"], ["o","rvbgy"], ["y","orvbg"],
        ["g","yorvb"], ["b","gyorv"], ["v","bgyor"]
    ]);
    if (lines) {
        let sum = 0;
        let index = 0;
        let rstring = rearrange(lines[0], preferences);
        for (const char of rstring.split('')) {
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
        console.log(`Part 2 Sum: ${sum}`);
    }
}

main();