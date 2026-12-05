//2026 Day 5 Part 1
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
    const combinations: string[][] = [];
    let sum = 0;

    for (const a of buttons) {
        for (const b of buttons) {
            for (const c of buttons) {
                combinations.push([a, b, c]);
            }
        }
    }

    const numbers = new Set<number>();
    for (const combination of combinations) {
        const m:microwave = new microwave("0");
        for (const b of combination) {
            m.processButton(b)
        }
        numbers.add(parseInt(m.val, 10));
    }

    for (const entry of numbers) sum += entry;

    console.log(`Part 1 val: ${sum}`);
}

main();