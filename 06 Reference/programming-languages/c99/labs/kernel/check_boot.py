"""Boot two independent guests; check monitor output and a fatal trap."""
from pathlib import Path
import selectors
import subprocess
import time

KERNEL = Path(__file__).resolve().parent / 'build/kernel.elf'


def boot(payload, expected):
    command = ['qemu-system-riscv64', '-machine', 'virt', '-smp', '1', '-m', '128M',
               '-nographic', '-monitor', 'none', '-bios', 'none', '-kernel', str(KERNEL)]
    process = subprocess.Popen(command, stdin=subprocess.PIPE, stdout=subprocess.PIPE,
                               stderr=subprocess.STDOUT)
    output = bytearray()
    selector = selectors.DefaultSelector()
    selector.register(process.stdout, selectors.EVENT_READ)
    deadline = time.monotonic() + 15
    sent = False
    try:
        while time.monotonic() < deadline:
            for key, _ in selector.select(timeout=0.2):
                chunk = key.fileobj.read1(4096)
                if not chunk:
                    raise AssertionError(f'QEMU exited early: {output!r}')
                output.extend(chunk)
            if not sent and b'monitor ready' in output:
                process.stdin.write(payload)
                process.stdin.flush()
                sent = True
            if all(item in output for item in expected):
                print(output.decode(errors='replace'))
                return
        raise AssertionError(f'Boot timed out: {output!r}')
    finally:
        selector.close()
        process.terminate()
        try:
            process.communicate(timeout=3)
        except subprocess.TimeoutExpired:
            process.kill()
            process.communicate()


boot(b'help\necho hello kernel\nversion\nquit\n',
     [b'scheduler: two stacks, three yields each', b'commands: help version echo quit',
      b'hello kernel\n', b'C99 monitor 1', b'bye', b'HALTED'])
boot(bytes([29]), [b'TRAP cause=0x0000000000000003', b'HALTED'])
print('Kernel boot, cooperative scheduling, monitor, and fatal-trap checks passed')
