//2026 Day 7 Part 1
import {AocLib} from "./aocLib";

type point = {x:number, y:number};

function midpoint(a: point, b: point): point {
    return {
        x: (a.x + b.x) / 2,
        y: (a.y + b.y) / 2
    };
}

async function main() {
    const lines = await AocLib.readFile('input.txt');
    if (lines) {
        let sum = 0;
        const locations: Map<string,point> = new Map();
        const garbageFrom: Map<string,number> = new Map();
        const garbageBetween: Map<string, number> = new Map();
        lines.sort((a,b) => {
            if ((a.indexOf('at') !== -1) && (b.indexOf('at') !== -1)) return 0;
            if ((a.indexOf('at') !== -1)) return -1;
            return 1;
        })
        while (lines.length >0) {
            const line = lines.shift()!;
            const splitline = line.split(' ');
            if (splitline.includes('at')) {
                const splitcoords = splitline[3].split(',');
                locations.set(splitline[0], {x:parseInt(splitcoords[0],10), y:parseInt(splitcoords[1],10)});
                continue;
            }
            if (splitline.includes('from')) {
                const splitmods = splitline[2].split(',');
                const base = locations.get(splitline[4]);
                if (base === undefined) {
                    garbageFrom.set(splitline[4],(garbageFrom.get(splitline[4]) ?? 0)+1);
                    console.log(`Cannot find base ${splitline[4]} for from - pushing line for retry later`)
                    if ((garbageFrom.get(splitline[4]) ?? 0) < 10) lines.push(line);
                    continue;
                }
                locations.set(splitline[0], {
                    x:base.x + parseInt(splitmods[0].replace("+",""), 10),
                    y:base.y + parseInt(splitmods[1].replace("+",""), 10),
                });
            }
            if (splitline.includes('between')) {
                const first = locations.get(splitline[3]);
                const second = locations.get(splitline[5]);
                if (first === undefined || second === undefined) {
                    console.log(`Cannot find pair ${splitline[3]} and ${splitline[5]} - pushing line for retry later`);
                    garbageBetween.set(`${splitline[3]}:${splitline[4]}`, (garbageBetween.get(`${splitline[3]}:${splitline[4]}`) ?? 0) + 1);
                    if ((garbageBetween.get(`${splitline[3]}:${splitline[4]}`) ?? 0) < 10) lines.push(line);
                    continue;
                }
                locations.set(splitline[0], midpoint(first, second));
            }
        }
        const shovel = locations.get("SHOVEL")!;
        console.log(`Part 1 Shovel: ${shovel.x},${shovel.y}`);
    }
}

main();