//2026 Day 5 Part 2
class microwave {
    public val: string;

    constructor(val: string) {
        this.val = val;
    }

    public processButton(b: string) {
        const blen = b.length;
        if (blen === 0) return;
        if (blen === 1) {
            this.val += b;
            return;
        }
        if (blen === 2 && b[0] === "*") {
            this.val = (parseInt(this.val, 10) * parseInt(b[1], 10)).toString();
            return;
        }
        if (blen === 2 && b[0] === "/") {
            this.val = (Math.floor(parseInt(this.val, 10) / parseInt(b[1], 10))).toString();
            return;
        }
        if (blen === 3 && b === "oct") {
            this.val = parseInt(this.val, 10).toString(8);
            return;
        }
        if (blen === 4 && b[1] === "-") {
            this.val = this.val.split(b[0]).join(b[3]);
        }
        if (blen === 4 && b === "bksp") {
            this.val = this.val.slice(0, this.val.length - 1);
            if (this.val === "") this.val = "0";
            return;
        }
    }
}

async function main() {
    const buttons:string[] = ["*9","0->3","/3","*5","5","oct","1->9","9","bksp"];
    //const buttons:string[] = ["9","*9","/2","1->9","oct","bksp"];
    const visited = new Set<string>(["0"]);
    const queue: string[] = ["0"];
    const numbers = new Set<number>();

    for (let i = 0; i < queue.length; i++) {
        const current = queue[i];

        for (const b of buttons) {
            const m = new microwave(current);
            m.processButton(b);

            if (m.val.length > 4) continue;
            if (visited.has(m.val)) continue;

            visited.add(m.val);
            queue.push(m.val);

            const n = parseInt(m.val, 10);
            if (n >= 0 && n <= 9999) {
                numbers.add(n);
            }
        }
    }

    let sum = 0;
    for (const entry of numbers) sum += entry;

    console.log(`Part 2 val: ${sum}`);
}

main();