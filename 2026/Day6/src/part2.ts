//2026 Day 6 Part 2
import {AocLib} from "./aocLib";

type point = { x: number, y: number };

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

function reconstructGrid(nodes: Map<number, number[]>): Map<number, point> {
    const corners = [...nodes.keys()].filter(id => nodes.get(id)!.length === 2);

    const a = corners[0];
    const da = distances(nodes, a);

    const adjacent = corners.slice(1)
        .sort((b, c) => da.get(b)! - da.get(c)!);

    const b = adjacent[0];
    const c = adjacent[1];

    const db = distances(nodes, b);
    const dc = distances(nodes, c);

    const w = da.get(b)!;
    const h = da.get(c)!;

    const coords = new Map<number, point>();

    for (const id of nodes.keys()) {
        coords.set(id, {
            x: (da.get(id)! - db.get(id)! + w) / 2,
            y: (da.get(id)! - dc.get(id)! + h) / 2
        });
    }

    return coords;
}

function locate(coords: Map<number, point>, known: Map<number, point>, target: number): point | undefined {
    const [firstId, firstPos] = [...known.entries()][0];

    for (const swap of [false, true]) {
        for (const sx of [-1, 1]) {
            for (const sy of [-1, 1]) {

                const transform = (p: point): point => ({
                    x: sx * (swap ? p.y : p.x),
                    y: sy * (swap ? p.x : p.y)
                });

                const origin = transform(coords.get(firstId)!);
                const dx = firstPos.x - origin.x;
                const dy = firstPos.y - origin.y;

                const actual = (id: number): point => {
                    const p = transform(coords.get(id)!);
                    return { x: p.x + dx, y: p.y + dy };
                };

                const valid = [...known.entries()].every(([id, p]) => {
                    const q = actual(id);
                    return p.x === q.x && p.y === q.y;
                });

                if (valid) return actual(target);
            }
        }
    }

    return undefined;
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

        const known = new Map<number, point>([
            [1, { x: 47, y: 30 }],
            [2, { x: 29, y: 59 }],
            [3, { x: 56, y: 35 }]
        ]);
        const coords = reconstructGrid(lights);
        const part2 = locate(coords, known, 2026);
        console.log(`Part 2 Coords: ${part2!.x},${part2!.y}`);
    }
}

main();