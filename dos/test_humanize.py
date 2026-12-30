"""Generator regressions: lexical safety, packed layouts, and forbidden source names."""
import unittest
import tempfile
from pathlib import Path
from unittest.mock import patch
import humanize
import verify

class HumanizeTests(unittest.TestCase):
    def test_identifiers_are_separate_from_literals_and_comments(self):
        text='sub_test("sub_test\\\"", \'x\'); /* sub_test */\n#define ALIAS sub_test\n'
        out=humanize.LEX.sub(lambda m: {'sub_test':'show_cards'}.get(m[0],m[0]),text)
        self.assertEqual(out,'show_cards("sub_test\\\"", \'x\'); /* sub_test */\n#define ALIAS show_cards\n')

    def test_packed_array_pointer_and_embedded_record_offsets(self):
        out=humanize.annotate_records('typedef struct inner { char text[3]; int n; } inner;\n'
              'struct outer { char lead; int far *ptr; inner slots[2]; long a,b; int (far *cb)(void); };')
        self.assertIn('offsetof(struct outer, slots)==0x5',out)
        self.assertIn('offsetof(struct outer, a)==0xF',out)
        self.assertIn('offsetof(struct outer, b)==0x13',out)
        self.assertIn('offsetof(struct outer, cb)==0x17',out)
        self.assertIn('sizeof(struct outer)==0x1B',out)

    def test_unknown_field_type_fails_closed(self):
        with self.assertRaises(ValueError):
            humanize.annotate_records('struct example { unknown_type value; };')

    def test_formatter_preserves_borland_directives_exactly(self):
        with tempfile.TemporaryDirectory(dir=humanize.HERE) as folder:
            root=Path(folder)
            directive='#pragma option -a- -Od -O -Z- -G- -k -r'
            path=root/'L2.C'
            path.write_text(directive+'\nint example(void){return 1;}\n')
            with patch.object(humanize,'HERE',root): humanize.format_sources()
            self.assertIn(directive+'\n',path.read_text())

    def test_generated_translation_units(self):
        verify.source_audit()

if __name__=='__main__': unittest.main()
