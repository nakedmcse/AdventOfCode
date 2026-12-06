//2026 Day 6 Part 1
import {AocLib} from "./aocLib";

function distances(nodes: Map<number, number[]>, start: number): Map<number, number> {
    const dist = new Map<number, number>([[start, 0]]);
    const queue: number[] = [start];

    for (let i = 0; i < queue.length; i++) {
        const current = queue[i];

        for (const next of nodes.get(current)!) {
            if (dist.has(next)) continue;
            dist.set(next, dist.get(current)! + 1);
            queue.push(next);
        }
    }
    return dist;
}

function findCenter(nodes: Map<number, number[]>): number {
    const corners = [...nodes.keys()].filter(id => nodes.get(id)!.length === 2);
    const maps = corners.map(id => distances(nodes, id));

    let center = -1;
    let best = Infinity;

    for (const id of nodes.keys()) {
        const maxDist = Math.max(...maps.map(m => m.get(id)!));
        if (maxDist < best) {
            best = maxDist;
            center = id;
        }
    }
    return center;
}

async function main() {
    const lines = await AocLib.readFile('input.txt');
    if (lines) {
        const lights: Map<number, number[]> = new Map();
        for (const line of lines) {
            const splitline = line.split('-');
            const id = parseInt(splitline[0], 10);
            const links = splitline[1].split(',')
                .map(l => parseInt(l, 10));

            if (!lights.has(id)) lights.set(id, []);

            for (const link of links) {
                if (!lights.has(link)) lights.set(link, []);
                if (!lights.get(id)!.includes(link)) lights.get(id)!.push(link);
                if (!lights.get(link)!.includes(id)) lights.get(link)!.push(id);
            }
        }
        console.log(`Part 1 Center Id: ${findCenter(lights)}`);
    }
}

main();