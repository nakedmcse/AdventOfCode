//2026 Day 8 Part 1
function extendString(s: string, n: number): string {
    const toCopy = s.slice(n-1,(n-1)+n);
    for (let i = toCopy.length - 1; i >= 0; i--) {
        s += toCopy[i];
    }
    return s;
}

async function main() {
    const targetStart = 1392-1;  // bullshit 1 indexing
    const targetLength = 16;
    const seed = "bvkfpthd";

    let current = seed;
    let step = 1;
    while (current.length < targetStart+targetLength+1) {
        current = extendString(current, step++);
    }
    const part1 = current.slice(targetStart, targetStart+targetLength);
    console.log(`Part 1 Pass: ${part1}`);
}

main();