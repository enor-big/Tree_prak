const byId = id => document.getElementById(id);
const canvas = byId('canvas');
const ctx = canvas.getContext('2d');
const mode = byId('mode');
const keyInput = byId('key');
const amount = byId('amount');
const status = byId('status');
const controls = [mode, ...['add', 'remove', 'random', 'clear'].map(byId)];
let nodes = [], count = 0, currentMode = 0, selected = null, busy = false;
let bounds = { min: 0, max: 0, depth: 0 };
let view = { x: 0, y: 0, scale: 1 };
let pointer, frame, play = null;
const reduceMotion = matchMedia('(prefers-reduced-motion: reduce)');
const rowHeight = 75;

function layout(records) {
    nodes = records.map(([parent, slot, red, height, priority, ...keys]) => ({
        parent, slot, red, height, priority, keys, children: [], x: 0, y: 0, depth: 0,
        width: currentMode === 3 ? keys.length * 106 : 76
    }));
    bounds = { min: Infinity, max: -Infinity, depth: 0 };
    for (const node of nodes) {
        if (node.parent >= 0) {
            const parent = nodes[node.parent];
            parent.children[node.slot] = node;
            node.depth = parent.depth + 1;
            node.y = node.depth * rowHeight;
        }
        bounds.depth = Math.max(bounds.depth, node.depth);
    }

    // Явный стек выдерживает длинные цепочки Splay.
    let cursor = 0;
    const stack = nodes.length ? [[nodes[0], false]] : [];
    while (stack.length) {
        const [node, place] = stack.pop();
        if (place) {
            if (currentMode === 3 && node.children.length) {
                node.x = (node.children[0].x + node.children.at(-1).x) / 2;
            } else {
                node.x = cursor + node.width / 2;
                cursor += node.width + 20;
            }
            bounds.min = Math.min(bounds.min, node.x - node.width / 2);
            bounds.max = Math.max(bounds.max, node.x + node.width / 2);
        } else if (currentMode === 3) {
            stack.push([node, true]);
            for (let i = node.children.length - 1; i >= 0; --i) stack.push([node.children[i], false]);
        } else {
            if (node.children[1]) stack.push([node.children[1], false]);
            stack.push([node, true]);
            if (node.children[0]) stack.push([node.children[0], false]);
        }
    }
}

function scheduleDraw() {
    if (frame === undefined) frame = requestAnimationFrame(() => { frame = undefined; draw(); });
}

function fit() {
    const w = canvas.clientWidth, h = canvas.clientHeight;
    if (nodes.length) {
        const scale = Math.min(1, (w - 38) / (bounds.max - bounds.min + 20),
            (h - 55) / (bounds.depth * rowHeight + 45));
        view = { x: w / 2 - (bounds.max + bounds.min) / 2 * scale, y: 38, scale };
    } else {
        view = { x: w / 2, y: 38, scale: 1 };
    }
    scheduleDraw();
}

function draw() {
    const w = canvas.clientWidth, h = canvas.clientHeight;
    const pixel = Math.min(2, window.devicePixelRatio || 1);
    const pw = Math.round(w * pixel), ph = Math.round(h * pixel);
    if (canvas.width !== pw || canvas.height !== ph) { canvas.width = pw; canvas.height = ph; }
    ctx.setTransform(pixel, 0, 0, pixel, 0, 0);
    ctx.clearRect(0, 0, w, h);
    const {x, y, scale} = view;
    const shown = n => {
        const sx = x + n.x * scale, sy = y + n.y * scale;
        return sx + n.width * scale > 0 && sx - n.width * scale < w &&
            sy > -30 && sy < h + 30;
    };

    ctx.strokeStyle = '#b6dfceb0';
    ctx.lineWidth = scale > .22 ? 1.4 : .65;
    ctx.beginPath();
    for (const n of nodes) {
        if (n.parent < 0) continue;
        const p = nodes[n.parent];
        if ((y + n.y * scale < 0) || (y + p.y * scale > h)) continue;
        if ((x + n.x * scale < 0 && x + p.x * scale < 0) ||
            (x + n.x * scale > w && x + p.x * scale > w)) continue;
        ctx.moveTo(x + p.x * scale, y + p.y * scale);
        ctx.lineTo(x + n.x * scale, y + n.y * scale);
    }
    ctx.stroke();
    ctx.textAlign = 'center';
    ctx.textBaseline = 'middle';
    ctx.font = 'bold ' + Math.max(9, Math.min(22, 14 * scale)) + 'px ui-monospace, monospace';
    for (const n of nodes) {
        if (!shown(n)) continue;
        if (play?.type === 'add' && n.keys.length === 1 && n.keys[0] === play.key) continue;
        if (play?.type === 'remove' && play.struck &&
            n.keys.length === 1 && n.keys[0] === play.key) continue;
        const nx = x + n.x * scale, ny = y + n.y * scale;
        const width = Math.max(2, n.width * scale), height = Math.max(2, 33 * scale);
        const chosen = n.keys.includes(selected);
        ctx.fillStyle = currentMode === 1 ? (n.red ? '#ae3427' : '#121d29') :
            n.parent < 0 ? '#ff7847' : '#ffebca';
        ctx.beginPath();
        ctx.roundRect(nx - width / 2, ny - height / 2, width, height, Math.min(height / 2, 12 * scale));
        ctx.fill();
        if (chosen || currentMode === 1) {
            ctx.lineWidth = chosen ? 2.5 : 1;
            ctx.strokeStyle = chosen ? '#ffc844' : '#e5c7b5';
            ctx.stroke();
        }
        if (scale < .46) continue;
        const cell = width / n.keys.length;
        n.keys.forEach((key, index) => {
            const left = nx - width / 2 + cell * index;
            if (index) {
                ctx.strokeStyle = '#785a3c70';
                ctx.lineWidth = 1;
                ctx.beginPath();
                ctx.moveTo(left, ny - height / 2);
                ctx.lineTo(left, ny + height / 2);
                ctx.stroke();
            }
            ctx.fillStyle = currentMode === 1 ? '#fff' : '#1a2730';
            const concealed = play?.key === key && (play.type === 'add' || play.struck);
            if (!concealed) ctx.fillText(key, left + cell / 2, ny, cell - 5);
        });
    }
    if (play) drawPlay(performance.now());
}

function keyPoint(key) {
    const node = nodes.find(n => n.keys.includes(key));
    if (!node) return null;
    const slot = node.keys.indexOf(key);
    return {
        x: view.x + (node.x + node.width * ((slot + .5) / node.keys.length - .5)) * view.scale,
        y: view.y + node.y * view.scale
    };
}

function animatePlay(type, key) {
    if (reduceMotion.matches) return Promise.resolve();
    let point = keyPoint(key);
    if (!point) return Promise.resolve();
    if (point.x < 22 || point.x > canvas.clientWidth - 22 ||
        point.y < 24 || point.y > canvas.clientHeight - 24) {
        fit();
        point = keyPoint(key);
    }
    return new Promise(resolve => {
        play = { type, key, point, start: performance.now(), struck: false, resolve };
        scheduleDraw();
    });
}

const mix = (a, b, t) => a + (b - a) * t;
const clamp = (x, lo, hi) => Math.min(hi, Math.max(lo, x));

function strokeLimb(color, width, ...points) {
    ctx.strokeStyle = color;
    ctx.lineWidth = width;
    ctx.lineCap = 'round';
    ctx.beginPath();
    ctx.moveTo(...points[0]);
    for (const point of points.slice(1)) ctx.lineTo(...point);
    ctx.stroke();
}

function drawPlayer(x, y, stride, reach, facing) {
    ctx.save();
    ctx.translate(x, y);
    ctx.scale(facing, 1);
    const step = Math.sin(stride) * 11;
    strokeLimb('#162737', 6, [-4, 17], [-5 + step, 26], [-6 + step, 34]);
    strokeLimb('#162737', 6, [4, 17], [5 - step, 26], [6 - step, 34]);
    strokeLimb('#fff3da', 4, [-6 + step, 34], [-1 + step, 34]);
    strokeLimb('#fff3da', 4, [6 - step, 34], [11 - step, 34]);
    strokeLimb('#eeb98b', 5, [-8, -3], [-15, 5 + step / 3], [-13, 13]);
    ctx.fillStyle = '#ff713d';
    ctx.beginPath();
    ctx.roundRect(-9, -8, 18, 27, 5);
    ctx.fill();
    strokeLimb('#ffe4b9', 2, [-7, 9], [7, 9]);
    strokeLimb('#eeb98b', 5, [7, -4], [13, mix(6, -15, reach)],
        [mix(12, 24, reach), mix(14, -25, reach)]);
    ctx.fillStyle = '#eeb98b';
    ctx.beginPath();
    ctx.arc(0, -17, 7, 0, Math.PI * 2);
    ctx.fill();
    ctx.fillStyle = '#192b39';
    ctx.beginPath();
    ctx.arc(-1, -19, 7, Math.PI, Math.PI * 2);
    ctx.fill();
    ctx.restore();
}

function drawBall(x, y, key, spin) {
    ctx.save();
    ctx.translate(x, y);
    ctx.rotate(spin);
    ctx.fillStyle = '#fff2d6';
    ctx.strokeStyle = '#141f2b';
    ctx.lineWidth = 1.5;
    ctx.beginPath();
    ctx.arc(0, 0, 14, 0, 2 * Math.PI);
    ctx.fill();
    ctx.stroke();
    ctx.save();
    ctx.clip();
    ctx.strokeStyle = '#ef682f';
    ctx.lineWidth = 2.4;
    for (let i = 0; i < 3; ++i) {
        ctx.rotate(Math.PI * 2 / 3);
        ctx.beginPath();
        ctx.moveTo(0, 0);
        ctx.quadraticCurveTo(8, -3, 10, -13);
        ctx.stroke();
    }
    ctx.restore();
    ctx.rotate(-spin);
    ctx.fillStyle = '#142431';
    ctx.font = 'bold 10px ui-monospace, monospace';
    ctx.textAlign = 'center';
    ctx.textBaseline = 'middle';
    ctx.fillText(key, 0, 0, 23);
    ctx.restore();
}

function drawPlay(now) {
    const animation = play;
    const { type, key, point, start } = animation;
    const elapsed = now - start;
    const adding = type === 'add';
    const width = canvas.clientWidth, height = canvas.clientHeight;
    const facing = point.x > width - 58 ? -1 : 1;
    const endX = clamp(point.x - facing * 24, 21, width - 21);
    const endY = clamp(point.y + 25, 30, height - 38);
    const approach = Math.min(1, elapsed / 540);
    const flight = clamp((elapsed - 540) / 490, 0, 1);
    const approachEase = 1 - (1 - approach) ** 2;
    const px = mix(clamp(endX - facing * 100, 19, width - 19), endX, approachEase);
    const py = mix(height + 27, endY, approachEase);
    const reach = approach < 1 ? clamp((approach - .66) / .34, 0, 1) : 1 - flight;
    drawPlayer(px, py - Math.sin(Math.PI * flight) * 8,
        approach < 1 ? approach * 30 : 0, reach, facing);

    if (adding || approach >= 1) {
        animation.struck = !adding;
        const fromX = adding ? px + facing * mix(13, 24, reach) : point.x;
        const fromY = adding ? py + mix(10, -25, reach) : point.y;
        const endBallX = adding ? point.x : (facing > 0 ? width + 52 : -52);
        const endBallY = adding ? point.y : Math.max(-35, point.y - 115);
        // После подброса точка старта мяча остаётся в поднятой руке.
        const bx = mix(adding && flight > 0 ? endX + facing * 24 : fromX, endBallX, flight);
        const by = mix(adding && flight > 0 ? endY - 25 : fromY, endBallY, flight) -
            Math.sin(Math.PI * flight) * 48;
        drawBall(bx, by, key, flight * (adding ? 7 : 12));
    }

    if (flight >= 1) {
        play = null;
        animation.resolve();
        scheduleDraw();
    } else {
        scheduleDraw();
    }
}

function zoom(mult, cx = canvas.clientWidth / 2, cy = canvas.clientHeight / 2) {
    if (play) return;
    const next = Math.min(4, Math.max(.00005, view.scale * mult));
    const factor = next / view.scale;
    view = { x: cx + (view.x - cx) * factor, y: cy + (view.y - cy) * factor, scale: next };
    scheduleDraw();
}

function integer(input, min, max) {
    const value = Number(input.value);
    return input.value.trim() && Number.isInteger(value) && value >= min && value <= max ? value : null;
}

async function command(action, value = 0) {
    if (busy) return;
    busy = true;
    controls.forEach(control => control.disabled = true);
    try {
        const response = await fetch('/tree?action=' + action + '&value=' + value, { method: 'POST' });
        if (!response.ok) throw Error(response.status);
        const result = await response.json();
        const single = result.status === 'ok' && count < 100;
        if (single && action === 'remove') await animatePlay('remove', value);
        count = result.count;
        currentMode = result.mode;
        mode.value = currentMode;
        if (action === 'add' && result.status === 'ok') selected = value;
        if (action === 'remove' && selected === value && result.status === 'ok') selected = null;
        if (action === 'clear') selected = null;
        layout(result.nodes);
        byId('score').textContent = count.toLocaleString('ru-RU');
        byId('tree-title').textContent = mode.selectedOptions[0].textContent;
        byId('details').textContent = nodes.length ? ' · Узлов: ' + nodes.length + ' · Высота: ' + bounds.depth : '';
        byId('empty').hidden = nodes.length > 0;
        amount.max = 10000 - count;
        const messages = {
            duplicate: 'Такой ключ уже есть.',
            missing: 'Ключ не найден.',
            limit: 'Превышен лимит в 10 000 ключей.',
            error: 'Ошибка операции C++.'
        };
        const success = {
            add: 'Добавлен ключ ' + value + '.',
            remove: 'Удалён ключ ' + value + '.',
            random: 'Добавлено случайных ключей: ' + value + '.',
            clear: 'Дерево очищено.',
            mode: 'Ключи перенесены в выбранный тип дерева.',
            view: 'Выбери ключ на схеме или введи его вручную.'
        };
        status.textContent = messages[result.status] || success[action];
        if (['view', 'mode', 'random', 'clear'].includes(action) || count <= 25 ||
            (single && action === 'add')) fit();
        else scheduleDraw();
        if (single && action === 'add') await animatePlay('add', value);
    } catch {
        mode.value = currentMode;
        status.textContent = 'Связь с C++ потеряна. Проверь терминал и обнови страницу.';
    } finally {
        busy = false;
        controls.forEach(control => control.disabled = false);
    }
}

function act(action) {
    const key = integer(keyInput, -2147483648, 2147483647);
    if (key === null) {
        status.textContent = 'Введи целый ключ от −2 147 483 648 до 2 147 483 647.';
        keyInput.focus();
    } else command(action, key);
}

byId('add').onclick = () => act('add');
byId('remove').onclick = () => act('remove');
byId('clear').onclick = () => command('clear');
keyInput.addEventListener('keydown', event => { if (event.key === 'Enter') act('add'); });
mode.onchange = () => command('mode', Number(mode.value));
byId('random').onclick = () => {
    const remaining = 10000 - count;
    const n = integer(amount, 1, remaining);
    if (n === null) status.textContent = remaining ? 'Доступно мест: ' + remaining + '.' : 'Достигнут лимит в 10 000 ключей.';
    else command('random', n);
};
byId('fit').onclick = () => { if (!play) fit(); };
byId('plus').onclick = () => zoom(1.5);
byId('minus').onclick = () => zoom(1 / 1.5);
canvas.addEventListener('wheel', event => {
    event.preventDefault();
    zoom(Math.exp(-Math.max(-120, Math.min(120, event.deltaY)) * .004), event.offsetX, event.offsetY);
}, { passive: false });
canvas.addEventListener('pointerdown', event => {
    if (event.button !== 0 || pointer || play) return;
    pointer = { id: event.pointerId, x: event.offsetX, y: event.offsetY, ox: view.x, oy: view.y };
    canvas.setPointerCapture(event.pointerId);
});
canvas.addEventListener('pointermove', event => {
    if (!pointer || pointer.id !== event.pointerId) return;
    const dx = event.offsetX - pointer.x, dy = event.offsetY - pointer.y;
    if (!pointer.drag && Math.hypot(dx, dy) < 4) return;
    pointer.drag = true;
    view.x = pointer.ox + dx;
    view.y = pointer.oy + dy;
    scheduleDraw();
});
canvas.addEventListener('pointerup', event => {
    if (!pointer || pointer.id !== event.pointerId) return;
    if (!pointer.drag && view.scale >= .35) {
        const x = (event.offsetX - view.x) / view.scale, y = (event.offsetY - view.y) / view.scale;
        const node = nodes.find(n => Math.abs(n.y - y) <= 17 && Math.abs(n.x - x) <= n.width / 2);
        if (node) {
            const index = Math.min(node.keys.length - 1, Math.floor((x - node.x + node.width / 2) / node.width * node.keys.length));
            selected = node.keys[index];
            keyInput.value = selected;
            status.textContent = 'Выбран ключ ' + selected + '.';
            scheduleDraw();
        }
    }
    pointer = null;
});
canvas.addEventListener('pointercancel', () => { pointer = null; });
new ResizeObserver(scheduleDraw).observe(canvas);
command('view');
