//2026 Day 11 Part 2
import {AocLib} from "./aocLib";

type interval = {lo: bigint, hi: bigint};

function mergeIntervals(ranges: interval[]): interval[] {
    ranges.sort((a, b) => a.lo < b.lo ? -1 : a.lo > b.lo ? 1 : 0);
    const merged: interval[] = [];

    for (const r of ranges) {
        const last = merged[merged.length - 1];
        if (last && r.lo <= last.hi + 1n) {
            if (r.hi > last.hi) last.hi = r.hi;
        } else {
            merged.push({...r});
        }
    }
    return merged;
}

function restrict(r: interval, condition: string, executed: boolean): interval | null {
    const parts = condition.split(' ');
    const n = BigInt(parts[2]);
    let lo = r.lo;
    let hi = r.hi;

    if (parts[1] === "<") {
        if (executed) hi = hi < n ? hi : n - 1n;
        else lo = lo >= n ? lo : n;
    } else {
        if (executed) lo = lo > n ? lo : n + 1n;
        else hi = hi <= n ? hi : n;
    }

    return lo <= hi ? {lo, hi} : null;
}

function reverseInstruction(line: string, ranges: interval[]): interval[] {
    const [instruction, condition] = line.split(' if ');
    const parts = instruction.split(' = ')[1].split(' ');
    const previous: interval[] = [];

    for (const r of ranges) {
        let candidate: interval;

        if (parts[0] === "acc") {
            const n = BigInt(parts[2]);
            const offset = parts[1] === "+" ? -n : n;
            candidate = {lo: r.lo + offset, hi: r.hi + offset};
        } else {
            const n = BigInt(parts[0]);
            candidate = {lo: n - r.hi, hi: n - r.lo};
        }

        if (condition === undefined) {
            previous.push(candidate);
            continue;
        }

        const executed = restrict(candidate, condition, true);
        const skipped = restrict(r, condition, false);

        if (executed) previous.push(executed);
        if (skipped) previous.push(skipped);
    }
    return mergeIntervals(previous);
}

async function main() {
    const lines = await AocLib.readFile('input.txt');
    if (lines) {
        let ranges: interval[] = [{lo: 2026n, hi: 2026n}];

        for (const line of lines.reverse()) {
            ranges = reverseInstruction(line, ranges);
        }

        let sum = 0n;
        for (const r of ranges) sum += r.hi - r.lo + 1n;

        console.log(`Intervals: ${ranges.length}`);
        console.log(`Part 2 Sum: ${sum}`);
    }
}

main();