const socket = new WebSocket(`ws://${location.host}/ws`);

const keyStack = [];

const speed = 100;

let currentKey = undefined;

function handleKey(key) {
    const values = {
        'w': [1, 1, 1, 1],
        's': [-1, -1, -1, -1],
        'a': [-1, 1, -1, 1],
        'd': [1, -1, 1, -1],
        'ArrowLeft': [-1, 1, 1, -1],
        'ArrowRight': [1, -1, -1, 1]
    }[key];

    if(!values) {
        return;
    }

    socket.send(values.map(v => v * speed).join(','));
}

addEventListener('keydown', (event) => {
    if(event.repeat) {
        return;
    }

    if(currentKey != undefined) {
        keyStack.push(currentKey);
    }
    handleKey(event.key);

    currentKey = event.key;

    console.log(keyStack);
});

addEventListener('keyup', () => {
    currentKey = keyStack.pop();

    console.log(keyStack);

    if(!currentKey) {
        socket.send('0,0,0,0');
        return;
    }

    handleKey(currentKey);
});