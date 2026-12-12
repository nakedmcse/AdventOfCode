//2026 Day 12 Part 1
import {AocLib} from "./aocLib";

type roomdef = { recursive: string[][], mundane: string[][] };
type readstate = "name" | "recursive" | "mundane" | "spacer";
type port = { x: number, y: number };
type edge = { to: number, cost: number };
type compressedroom = { size: number, ports: port[], edges: edge[][] };
type queueitem = { node: number, cost: number };

class MinHeap {
    private items: queueitem[] = [];

    public get length(): number {
        return this.items.length;
    }

    public push(item: queueitem) {
        const a = this.items;
        let i = a.length;
        a.push(item);

        while (i > 0) {
            const p = Math.floor((i - 1) / 2);
            if (a[p].cost <= a[i].cost) break;
            [a[p], a[i]] = [a[i], a[p]];
            i = p;
        }
    }

    public pop(): queueitem {
        const a = this.items;
        const result = a[0];
        const last = a.pop()!;

        if (a.length === 0) return result;

        a[0] = last;
        let i = 0;

        while (true) {
            let smallest = i;
            const l = i * 2 + 1;
            const r = i * 2 + 2;

            if (l < a.length && a[l].cost < a[smallest].cost) smallest = l;
            if (r < a.length && a[r].cost < a[smallest].cost) smallest = r;
            if (smallest === i) break;

            [a[i], a[smallest]] = [a[smallest], a[i]];
            i = smallest;
        }

        return result;
    }
}

function addEdge(edges: edge[][], a: number, b: number, cost: number) {
    edges[a].push({to: b, cost});
    edges[b].push({to: a, cost});
}

function dijkstra(edges: edge[][], start: number): Float64Array {
    const distances = new Float64Array(edges.length);
    distances.fill(Infinity);
    distances[start] = 0;

    const queue = new MinHeap();
    queue.push({node: start, cost: 0});
    while (queue.length > 0) {
        const current = queue.pop();
        if (current.cost !== distances[current.node]) continue;

        for (const e of edges[current.node]) {
            const cost = current.cost + e.cost;
            if (cost >= distances[e.to]) continue;
            distances[e.to] = cost;
            queue.push({node: e.to, cost});
        }
    }
    return distances;
}

function isBoundary(p: port, size: number): boolean {
    return p.x === 0 || p.y === 0 || p.x === size - 1 || p.y === size - 1;
}

function compressGraph(size: number, nodes: port[], edges: edge[][]): compressedroom {
    const visited = new Uint8Array(nodes.length);
    const ports: port[] = [];
    const compressedEdges: edge[][] = [];

    for (let i = 0; i < nodes.length; i++) {
        if (visited[i]) continue;

        // Find the connected component
        const stack: number[] = [i];
        const boundary: number[] = [];
        visited[i] = 1;

        while (stack.length > 0) {
            const current = stack.pop()!;
            if (isBoundary(nodes[current], size)) boundary.push(current);
            for (const e of edges[current]) {
                if (visited[e.to]) continue;
                visited[e.to] = 1;
                stack.push(e.to);
            }
        }

        // Component must connect at least two boundary points
        if (boundary.length < 2) continue;
        const offset = ports.length;
        for (const b of boundary) {
            ports.push(nodes[b]);
            compressedEdges.push([]);
        }

        // Shortest paths between boundary points
        for (let j = 0; j < boundary.length - 1; j++) {
            const distances = dijkstra(edges, boundary[j]);
            for (let k = j + 1; k < boundary.length; k++) {
                addEdge(
                    compressedEdges,
                    offset + j,
                    offset + k,
                    distances[boundary[k]]
                );
            }
        }
    }

    return {size, ports, edges: compressedEdges};
}

function compressMundane(grid: string[][]): compressedroom {
    const size = grid.length;
    const nodes: port[] = [];
    const edges: edge[][] = [];
    const lookup = new Map<string, number>();

    for (let y = 0; y < size; y++) {
        for (let x = 0; x < size; x++) {
            if (grid[y][x] !== ".") continue;
            lookup.set(`${x},${y}`, nodes.length);
            nodes.push({x, y});
            edges.push([]);
        }
    }

    for (let i = 0; i < nodes.length; i++) {
        const {x, y} = nodes[i];
        const right = lookup.get(`${x+1},${y}`);
        const down = lookup.get(`${x},${y+1}`);
        if (right !== undefined) addEdge(edges, i, right, 1);
        if (down !== undefined) addEdge(edges, i, down, 1);
    }

    return compressGraph(size, nodes, edges);
}

function compressRecursive(grid: string[][], rooms: Map<string, compressedroom>): compressedroom {
    const childSize = rooms.get(grid[0][0])!.size;
    const size = grid.length * childSize;

    const nodes: port[] = [];
    const edges: edge[][] = [];
    const lookup = new Map<string, number>();

    // Assemble the compressed child rooms
    for (let y = 0; y < grid.length; y++) {
        for (let x = 0; x < grid[y].length; x++) {
            const room = rooms.get(grid[y][x])!;
            const offset = nodes.length;

            for (const p of room.ports) {
                const px = x * childSize + p.x;
                const py = y * childSize + p.y;

                lookup.set(`${px},${py}`, nodes.length);
                nodes.push({x: px, y: py});
                edges.push([]);
            }

            // Copy the internal edges of the child room
            for (let i = 0; i < room.edges.length; i++) {
                for (const e of room.edges[i]) {
                    edges[offset+i].push({
                        to: offset + e.to,
                        cost: e.cost
                    });
                }
            }
        }
    }

    // Connect matching ports across boundaries
    for (let i = 0; i < nodes.length; i++) {
        const {x, y} = nodes[i];
        if (x % childSize === childSize - 1) {
            const right = lookup.get(`${x+1},${y}`);
            if (right !== undefined) addEdge(edges, i, right, 1);
        }
        if (y % childSize === childSize - 1) {
            const down = lookup.get(`${x},${y+1}`);
            if (down !== undefined) addEdge(edges, i, down, 1);
        }
    }

    return compressGraph(size, nodes, edges);
}

function crossingCost(room: compressedroom): number {
    let best = Infinity;
    for (let i = 0; i < room.ports.length; i++) {
        if (room.ports[i].x !== 0) continue;

        for (const e of room.edges[i]) {
            if (room.ports[e.to].x !== room.size - 1) continue;
            best = Math.min(best, e.cost);
        }
    }
    return best;
}

async function main() {
    const lines = await AocLib.readFile('input.txt');
    if (lines) {
        const roomdefs: Map<string, roomdef> = new Map();
        let currentstate: readstate = "name";
        let name = "";
        let room: roomdef = {recursive: [], mundane: []};

        for (const line of lines) {
            if (currentstate === "name" && line === "") {
                currentstate = "recursive";
                continue;
            }
            if (currentstate === "recursive" && line === "") {
                currentstate = "mundane";
                continue;
            }
            if (currentstate === "mundane" && line === "") {
                currentstate = "spacer";
                roomdefs.set(name, room);
                name = "";
                room = {recursive: [], mundane: []};
                continue;
            }
            if (currentstate === "spacer" && line === "") {
                currentstate = "name";
                continue;
            }

            if (currentstate === "name") {
                const splitline = line.split('"');
                name = splitline[1]!;
                continue;
            }
            if (currentstate === "recursive") {
                room.recursive.push(line.split(''));
                continue;
            }
            if (currentstate === "mundane") {
                room.mundane.push(line.split(''));
            }
        }

        if (name !== "") roomdefs.set(name, room);

        // Compress mundane rooms
        let compressed = new Map<string, compressedroom>();

        for (const [name, room] of roomdefs) {
            const result = compressMundane(room.mundane);
            compressed.set(name, result);
            //console.log(`Depth 0: ${name}, size ${result.size}, ports ${result.ports.length}`);
        }

        // Depths 1-9: recursively combine compressed rooms
        for (let depth = 1; depth <= 9; depth++) {
            const next = new Map<string, compressedroom>();
            for (const [name, room] of roomdefs) {
                const result = compressRecursive(room.recursive, compressed);
                next.set(name, result);
                //console.log(`Depth ${depth}: ${name}, size ${result.size}, ports ${result.ports.length}`);
            }
            compressed = next;
        }

        const sum = crossingCost(compressed.get("T")!);
        console.log(`Part 1 Sum: ${sum}`);
    }
}

main();