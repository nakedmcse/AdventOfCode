//2026 Day 8 Part 2
function getChar(seed: string, index: number): string {
    while (index >= seed.length) {
        const n = Math.ceil((Math.sqrt(1 + 8 * (index - seed.length + 1)) - 1) / 2);

        const prevLength = seed.length + (n * (n - 1)) / 2;
        const offset = index - prevLength;
        index = 2 * n - 2 - offset;
    }
    return seed[index];
}

async function main() {
    const targetStart = 1392-1+100000000000000;  // bullshit 1 indexing
    const targetLength = 16;
    const seed = "bvkfpthd";

    let result = "";
    for (let i = 0; i < targetLength; i++) result += getChar(seed, targetStart + i)
    console.log(`Part 2 Pass: ${result}`);
}

main();