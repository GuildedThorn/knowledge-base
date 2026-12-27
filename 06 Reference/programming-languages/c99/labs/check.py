"""Behavior checks for the course labs. Run with: make test."""
from pathlib import Path
import subprocess
import sys
import tempfile

BUILD = Path(sys.argv[1] if len(sys.argv) > 1 else 'build').resolve()


def run(name, data=b'', args=(), status=0):
    result = subprocess.run([str(BUILD / name), *args], input=data, capture_output=True,
                            timeout=10)
    assert result.returncode == status, (name, data, result.returncode, result.stderr)
    return result.stdout, result.stderr


expected = {
    'hello': b'Hello, C99!\n',
    'values': b'whole = 3, remainder = 1\nshare = 3.5\nnow = 8\n',
    'choices': b'cool\n',
    'loops': b'i=1 total=1\ni=2 total=3\ni=3 total=6\ni=4 total=10\n',
    'functions': b'0 C = 32.0 F\n100 C = 212.0 F\n',
    'arrays': b'count=3 mean=20.0\n',
    'pointers': b'a=8 b=3\n',
    'records': b'sensor=2 temperature=21.5 ok=1\n',
    'allocation': b'first=0 last=30\n',
    'ring-demo': b'AB\n',
    'ring-shared': b'AB\n',
    'ring-test': b'ring tests passed\n',
    'vector-test': b'vector tests passed\n',
}
for name, output in expected.items():
    assert run(name)[0] == output, name
assert run('input', b'42\n')[0] == b'you entered 42\n'
for invalid in (b'', b'wat\n', b'42x\n', b'9' * 200 + b'\n', b'12'):
    run('input', invalid, status=1)
with tempfile.TemporaryDirectory(prefix='c99-files-') as directory:
    sample = Path(directory) / 'sample.bin'
    sample.write_bytes(b'hello\x00world')
    assert run('files', args=[str(sample)])[0] == b'bytes=11\n'
    run('files', args=[str(sample) + '.missing'], status=1)

assert run('minish', b'printf hello|wc -c\n')[0].strip() == b'5'
# Exceeds a normal pipe's capacity: both stages must run before waiting.
assert run('minish', b'seq 1 20000 | wc -l\n')[0].strip() == b'20000'
assert run('minish', b'cd /\npwd\n')[0] == b'/\n'
run('minish', b'course-command-that-does-not-exist\n', status=127)
run('minish', b'echo "unsupported"\n', status=2)
run('minish', b'| wc\n', status=2)
run('minish', b'echo a | cat | cat\n', status=2)
output, error = run('minish', b'x' * 300 + b'\necho recovered\n')
assert output == b'recovered\n' and b'input rejected' in error
output, error = run('minish', b'echo bad\x00suffix\necho recovered\n')
assert output == b'recovered\n' and b'input rejected' in error
assert run('minish', b'echo final')[0] == b'final\n'

assert run('monitor', b'version\r\necho hello\nquit\n')[0] == b'C99 monitor 1\nhello\nbye\n'
assert run('monitor', b'echo ab\bC\n')[0] == b'aC\n'
for rejected in (b'x' * 128, b'echo bad\x00suffix', b'echo bad\x01'):
    output, _ = run('monitor', rejected + b'\necho recovered\n')
    assert output == b'error: line rejected\nrecovered\n'
assert b'too many arguments' in run('monitor', b'echo 1 2 3 4 5 6 7 8\n')[0]
assert b'unsupported syntax' in run('monitor', b'echo "x"\n')[0]
assert run('monitor', b'echo ' + b'a' * 122 + b'\n')[0] == b'a' * 122 + b'\n'
print('All hosted lesson, library, pipeline, and monitor checks passed')
