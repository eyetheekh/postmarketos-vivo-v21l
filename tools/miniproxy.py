# Minimal HTTP/HTTPS (CONNECT) forward proxy for the phone's package downloads.
# Bind it to the PC's USB-network address (172.16.42.2) so only the phone on
# the USB link can use it.
# usage: python3 miniproxy.py PORT [BIND_ADDR]
import asyncio
import sys
from urllib.parse import urlsplit


async def pipe(reader, writer):
    try:
        while data := await reader.read(65536):
            writer.write(data)
            await writer.drain()
    except (ConnectionError, asyncio.IncompleteReadError):
        pass
    finally:
        writer.close()


async def handle(cr, cw):
    try:
        head = await cr.readuntil(b'\r\n\r\n')
    except (asyncio.IncompleteReadError, asyncio.LimitOverrunError, ConnectionError):
        cw.close()
        return
    lines = head.decode('latin-1').split('\r\n')
    method, target, version = lines[0].split(' ', 2)
    try:
        if method == 'CONNECT':
            host, port = target.rsplit(':', 1)
            ur, uw = await asyncio.open_connection(host, int(port))
            cw.write(b'HTTP/1.1 200 Connection established\r\n\r\n')
            await cw.drain()
        else:
            u = urlsplit(target)
            ur, uw = await asyncio.open_connection(u.hostname, u.port or 80)
            path = (u.path or '/') + ('?' + u.query if u.query else '')
            hdrs = [l for l in lines[1:] if l and not l.lower().startswith(('proxy-', 'connection:'))]
            req = '\r\n'.join([f'{method} {path} {version}', *hdrs, 'Connection: close', '', ''])
            uw.write(req.encode('latin-1'))
            await uw.drain()
    except OSError as e:
        cw.write(f'HTTP/1.1 502 Bad Gateway\r\n\r\n{e}'.encode())
        cw.close()
        return
    print(method, target, flush=True)
    await asyncio.gather(pipe(cr, uw), pipe(ur, cw))


async def main(port):
    server = await asyncio.start_server(handle, BIND, port)
    async with server:
        await server.serve_forever()


BIND = sys.argv[2] if len(sys.argv) > 2 else '127.0.0.1'
asyncio.run(main(int(sys.argv[1])))
