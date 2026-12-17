#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef int16_t i16;
typedef uint16_t u16;
typedef uint32_t u32;

typedef float f32;

void write_16(FILE *fp, u16 n) { fwrite(&n, sizeof(u16), 1, fp); }

void write_32(FILE *fp, u32 n) { fwrite(&n, sizeof(u32), 1, fp); }

#define WRITE_STR(fp, s) fwrite((s), sizeof(s) - 1, 1, fp)

#define FREQ 48000
#define M_PI 3.14159265358979323846
#define PHI 1.618033988749894
#define BPM 60.0
#define note_bias 60.0 / BPM

struct {
    f32 wn;
    f32 hn;
    f32 qn;
    f32 en;
    f32 sn;
    f32 tn;
} note_values[] = {
    {note_bias * 4}, // whole note
    {note_bias * 2}, // half note
    {note_bias},     // quarter note
    {note_bias / 2}, // eight note
    {note_bias / 4}, // sixteenth note
    {note_bias / 8}, // 32nd note
};

int main() {
    FILE *fp = fopen("hello.wav", "w");
    if (fp == NULL) {
        perror("failed to open file");
        return 1;
    }

    // TODO: write parser/enum table that contains note values.
    // user can enter notes as a dict {note, dur} and it will play.
    struct {
        f32 freq;
        f32 dur;
    } notes[] = {
        {554.37, BPM / 76},  {622.25, BPM / 76},  {415.3, BPM / 114},
        {622.25, BPM / 76},  {698.46, BPM / 76},  {830.61, BPM / 456},
        {739.99, BPM / 456}, {698.46, BPM / 456}, {554.45, BPM / 456},
        {554.37, BPM / 76},  {622.25, BPM / 76},  {415.3, BPM / 32},
        {415.13, BPM / 456}, {415.13, BPM / 456}, {466.16, BPM / 456},
        {554.45, BPM / 114},
    };

    u32 num_notes = sizeof(notes) / sizeof(notes[0]);

    f32 duration = 0.0f;
    for (u32 i = 0; i < num_notes; i++) {
        duration += notes[i].dur;
    }

    u32 num_sample = (u32)(duration * FREQ);
    u32 file_size = num_sample * sizeof(u16);
    u32 subchunk_size = file_size + 36; // 36 because 44 - 8
    u16 num_channels = 1;
    u16 bits_per_sample = 16;
    u32 byte_rate = FREQ * num_channels * (bits_per_sample / 8);
    u16 block_align = num_channels * (bits_per_sample / 8);

    // define RIFF chunk
    WRITE_STR(fp, "RIFF");
    write_32(fp, file_size);
    WRITE_STR(fp, "WAVE");

    // chunk describing the data format
    WRITE_STR(fp, "fmt "); // space needed as it needs to be 4 bytes
    write_32(fp, 16);
    write_16(fp, 1); // fmt type
    write_16(fp, num_channels);
    write_32(fp, FREQ);
    write_32(fp, byte_rate);
    write_16(fp, block_align);
    write_16(fp, bits_per_sample);

    // chunk containing sampled data
    WRITE_STR(fp, "data");
    write_32(fp, file_size);

    // logic to actually generate the file and provide notes in hz
    u32 cur_note = 0;
    f32 cur_note_start = 0;
    for (u32 i = 0; i < num_sample; i++) {
        f32 t = (f32)i / FREQ; // time variable

        f32 y = 0.0f;

        if (cur_note < num_notes) {

            // sine wave - s(t)=sin(2πft)
            /* y = 0.05f * tanf(t * notes[cur_note].freq * 2.0f * (f32)M_PI); */

            // triangle wave - s(t)=4|​ft−⌊ft+21​⌋ ​−1
            /* y = 4 / (notes[cur_note].freq * t) - */
            /*     (floorf((notes[cur_note].freq * t) + 21)) - 1; */

            // square wave - s(t)=sgn(sin(2πft))

            // sawtooth wave - s(t)=2(t%f1​)f−1,
            y = 2 * (fmod(t, (notes[cur_note].freq / 1))) *
                    notes[cur_note].freq -
                1;

            if (t > cur_note_start + notes[cur_note].dur) {
                cur_note++;
                cur_note_start = t;
            }
        }

        i16 sample = (i16)(y * 32767.0f);
        write_16(fp, sample);
    }

    fclose(fp);
    return 0;
}
