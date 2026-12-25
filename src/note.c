#include "note.h"

Note noteFromMidi(int noteNumber)
{
	Note note;
	note.noteName = noteNumber % 12;
	note.octave = (noteNumber / 12) - 2;
	return note;
}

int noteToMidi(Note note)
{
	return note.noteName + 12 * (note.octave + 2);
}
