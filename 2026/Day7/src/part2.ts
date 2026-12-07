// 2026 Day 7 Part 2
import { AocLib } from "./aocLib";
import { init } from "z3-solver";

async function main() {
    const lines = await AocLib.readFile("input.txt");
    if (!lines) return;

    const { Context } = await init();
    const { Optimize, Real, And } = new Context("main");

    const solver = new Optimize();

    function makePoint(name: string) {
        return {
            x: Real.const(`${name}_x`),
            y: Real.const(`${name}_y`)
        };
    }

    const locations = new Map<string, ReturnType<typeof makePoint>>();

    function getPoint(name: string) {
        if (!locations.has(name)) locations.set(name, makePoint(name));
        return locations.get(name)!;
    }

    for (const line of lines) {
        if (!line.trim()) continue;
        const s = line.trim().split(/\s+/);
        const a = getPoint(s[0]);

        if (s.includes("at")) {
            const [x, y] = s[3].split(",").map(Number);

            solver.addSoft(And(
                a.x.eq(x),
                a.y.eq(y)
            ), 1);
        }
        else if (s.includes("from")) {
            const [dx, dy] = s[2].split(",").map(Number);
            const b = getPoint(s[4]);

            solver.addSoft(And(
                a.x.eq(b.x.add(dx)),
                a.y.eq(b.y.add(dy))
            ), 1);
        }
        else if (s.includes("between")) {
            const b = getPoint(s[3]);
            const c = getPoint(s[5]);

            solver.addSoft(And(
                a.x.mul(2).eq(b.x.add(c.x)),
                a.y.mul(2).eq(b.y.add(c.y))
            ), 1);
        }
    }

    console.log("Solving...");
    const result = await solver.check();

    if (result !== "sat") {
        console.log("Solver returned:", result);
        return;
    }

    const model = solver.model();
    function printLocation(name: string) {
        const p = getPoint(name);

        const x = model.eval(p.x).toString();
        const y = model.eval(p.y).toString();

        console.log(`Part 2 ${name}: ${x},${y}`);
    }

    printLocation("X");
}

main();