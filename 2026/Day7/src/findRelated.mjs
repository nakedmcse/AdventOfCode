// 2026 AoC Day 7
import fs from 'fs/promises';

function findMention(lines, target) {
    const foundLines = [];
    for (const line of lines) {
        const splitline = line.split(' ');
        if (splitline[0] === target) {
            foundLines.push(line);
            continue;
        }
        if (splitline.length === 5 && splitline[4] === target) {
            foundLines.push(line);
            continue;
        }
        if (splitline.length === 6 && (splitline[3] === target || splitline[5] === target)) {
            foundLines.push(line);
        }
    }
    return foundLines;
}

function findRelated(lines, target) {
    const related = [];
    for (const line of lines) {
        const splitline = line.split(' ');
        if (splitline[0] !== target) related.push(splitline[0]);
        if (splitline.length === 5 && splitline[4] !== target) related.push(splitline[4]);
        if (splitline.length === 6 && splitline[3] !== target) related.push(splitline[3]);
        if (splitline.length === 6 && splitline[5] !== target) related.push(splitline[5]);
    }
    const dedupe = new Set(related);
    return [...dedupe];
}

fs.readFile('../input.txt', 'utf8').then(data => {
    const lines = data.split('\n');
    const output = [];
    const queue = [];
    const seen= [];

    queue.push("X");
    while (queue.length > 0) {
        const t = queue.shift();
        if (seen.includes(t)) continue;
        seen.push(t);
        const mentions = findMention(lines, t);
        if (mentions.length > 0) {
            output.push(...mentions);
            const relations = findRelated(mentions, t);
            if (relations.length > 0) queue.push(...relations);
        }
    }

    const dedupe = new Set(output);

    for (const l of [...dedupe]) {
        console.log(l);
    }
})