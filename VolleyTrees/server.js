const http = require('node:http');
const { spawn, spawnSync } = require('node:child_process');
const { createReadStream } = require('node:fs');
const { join } = require('node:path');
const readline = require('node:readline');

const binary = join(__dirname, process.platform === 'win32' ? 'trees.exe' : 'trees');
const build = spawnSync(process.env.CXX || 'g++',
    ['-std=c++17', '-O2', 'back/main.cpp', '-o',
        process.platform === 'win32' ? 'trees.exe' : 'trees'],
    { cwd: __dirname, stdio: 'inherit' });
if (build.error || build.status !== 0) {
    console.error('Не удалось собрать C++. Проверьте g++ в PATH или задайте CXX.');
    process.exit(1);
}

const backend = spawn(binary, { stdio: ['pipe', 'pipe', 'inherit'] });
let healthy = true;
const queue = [];
function stopBackend() {
    healthy = false;
    while (queue.length) {
        const response = queue.shift();
        response.writeHead(503).end('C++ backend unavailable');
    }
}
backend.on('exit', stopBackend);
backend.on('error', stopBackend);
backend.stdin.on('error', stopBackend);
readline.createInterface({ input: backend.stdout }).on('line', line => {
    const response = queue.shift();
    if (response) response.writeHead(200, {
        'Content-Type': 'application/json; charset=utf-8',
        'Cache-Control': 'no-store'
    }).end(line);
});

const assets = {
    '/': ['index.html', 'text/html'],
    '/style.css': ['style.css', 'text/css'],
    '/app.js': ['app.js', 'text/javascript']
};
const server = http.createServer((request, response) => {
    const url = new URL(request.url, 'http://localhost');
    if (request.method === 'POST' && url.pathname === '/tree') {
        const action = url.searchParams.get('action');
        const raw = url.searchParams.get('value');
        const value = Number(raw);
        if (!['view', 'add', 'remove', 'random', 'mode', 'clear'].includes(action) ||
            !raw || !/^-?\d+$/.test(raw) || !Number.isInteger(value) ||
            value < -2147483648 || value > 2147483647 ||
            (action === 'mode' && (value < 0 || value > 4))) {
            return response.writeHead(400).end('Invalid command');
        }
        if (!healthy) return response.writeHead(503).end('C++ backend unavailable');
        queue.push(response);
        backend.stdin.write(action + ' ' + value + '\n');
        return;
    }
    const asset = assets[url.pathname];
    if (!asset || request.method !== 'GET') return response.writeHead(404).end();
    response.writeHead(200, { 'Content-Type': asset[1] + '; charset=utf-8' });
    createReadStream(join(__dirname, 'front', asset[0])).pipe(response);
});
server.on('error', error => {
    console.error(error.message);
    backend.kill();
    process.exitCode = 1;
});
process.on('exit', () => backend.kill());
const port = Number(process.env.PORT || 4173);
server.listen(port, '127.0.0.1', () => console.log('VolleyTrees: http://127.0.0.1:' + port));
