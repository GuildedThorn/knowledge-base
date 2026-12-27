"""Check vault links, lesson/exercise coverage, and full C examples in the notes.

Run from any directory with Python 3 and a hosted C compiler available.
This complements labs/check.py and the QEMU boot checks.
"""
from pathlib import Path
import re
import subprocess
import tempfile

COURSE = Path(__file__).resolve().parent
VAULT = COURSE.parents[2]
notes = sorted(COURSE.rglob('*.md'))
lessons = sorted((COURSE / 'lessons').glob('*.md'))
assert [int(note.name[:2]) for note in lessons] == list(range(22))
exercises = set()
examples = 0
with tempfile.TemporaryDirectory(prefix='verify-c99-notes-') as directory:
    temp = Path(directory)
    for note in notes:
        body = note.read_text()
        assert body.startswith('---\n'), f'Missing metadata: {note}'
        frontmatter = body.split('---', 2)[1]
        for key in ('summary:', 'status:', 'tags:', 'private:'):
            assert key in frontmatter, (note, key)
        summary = re.search(r'^summary: (.+)$', frontmatter, re.M).group(1)
        assert len(summary.strip('"')) <= 160, (note, len(summary))
        assert len(re.findall(r'^```', body, re.M)) % 2 == 0, note
        for target in re.findall(r'\[\[([^]|]+)(?:\|[^]]+)?\]\]', body):
            assert (VAULT / (target.split('#')[0] + '.md')).exists(), (note, target)
        if note.parent.name == 'lessons':
            found = re.findall(r'\*\*(\d{2}[AB])\.\*\*', body)
            assert found == [note.name[:2] + 'A', note.name[:2] + 'B'], (note, found)
            exercises.update(found)
        for code in re.findall(r'^```c\n(.*?)^```', body, re.M | re.S):
            if not re.search(r'\bint main\s*\(', code):
                continue  # Explicit teaching fragments need their enclosing context.
            source = temp / f'example-{examples}.c'
            source.write_text(code)
            subprocess.run(['cc', '-std=c99', '-Wall', '-Wextra', '-Wpedantic',
                            '-Werror', '-Og', '-c', str(source), '-o', str(source.with_suffix('.o'))],
                           check=True)
            examples += 1
solutions = set(re.findall(r'\*\*(\d{2}[AB])\.\*\*', (COURSE / 'solutions.md').read_text()))
assert exercises == solutions and len(exercises) == 44
words = sum(len(note.read_text().split()) for note in notes)
print(f'Validated {len(notes)} C99 notes, 22 lessons, 44 exercise/solution pairs, '
      f'{examples} complete C examples, approximately {words:,} words')
