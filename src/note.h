#pragma once

typedef enum
{
	NoteName_c,
	NoteName_cs,
	NoteName_d,
	NoteName_ds,
	NoteName_e,
	NoteName_f,
	NoteName_fs,
	NoteName_g,
	NoteName_gs,
	NoteName_a,
	NoteName_as,
	NoteName_b
} NoteName;

typedef struct
{
	NoteName noteName;
	int octave;
} Note;

Note noteFromMidi(int noteNumber);

int noteToMidi(Note note);
