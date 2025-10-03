#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#define SAMPLE_RATE 44100
#define AMPLITUDE 30000

extern void generate_wave(int16_t *buffer, int frames, int frequency);

typedef struct {
    int freq;
    float duration;
} Note;

Note mario_theme[] = {
    {659,0.125},{659,0.125},{0,0.125},{659,0.125},{0,0.125},{523,0.125},{659,0.125},{0,0.125},
    {784,0.125},{0,0.25},{392,0.25},
    {523,0.25},{392,0.125},{330,0.25},{440,0.125},{494,0.125},{466,0.125},{440,0.125},{392,0.125},{659,0.125},{784,0.125},{880,0.25},
    {698,0.25},{784,0.125},{659,0.125},{523,0.125},{587,0.125},{494,0.125},{523,0.125},{0,0.125},
    {392,0.125},{330,0.125},{440,0.125},{494,0.25},{466,0.125},{440,0.125},{392,0.125},{659,0.125},{784,0.125},{880,0.25},
    {698,0.25},{784,0.125},{659,0.125},{523,0.125},{587,0.125},{494,0.125}
};

void write_wav_header(FILE *f, int data_size) {
    fwrite("RIFF", 1, 4, f);
    int chunk_size = 36 + data_size;
    fwrite(&chunk_size, 4, 1, f);
    fwrite("WAVE", 1, 4, f);
    fwrite("fmt ", 1, 4, f);
    int subchunk1_size = 16;
    fwrite(&subchunk1_size, 4, 1, f);
    short audio_format = 1;
    fwrite(&audio_format, 2, 1, f);
    short num_channels = 1;
    fwrite(&num_channels, 2, 1, f);
    int sample_rate = SAMPLE_RATE;
    fwrite(&sample_rate, 4, 1, f);
    int byte_rate = SAMPLE_RATE * 2;
    fwrite(&byte_rate, 4, 1, f);
    short block_align = 2;
    fwrite(&block_align, 2, 1, f);
    short bits_per_sample = 16;
    fwrite(&bits_per_sample, 2, 1, f);
    fwrite("data", 1, 4, f);
    fwrite(&data_size, 4, 1, f);
}

int main() {
    FILE *wav = fopen("mario.wav", "wb");
    if (!wav) {
        perror("fopen");
        return 1;
    }

    // Calculate total frames
    int totalNotes = sizeof(mario_theme)/sizeof(Note);
    int totalFrames = 0;
    for(int i=0; i<totalNotes; i++){
        totalFrames += (int)(mario_theme[i].duration * SAMPLE_RATE);
    }

    // Write WAV header
    write_wav_header(wav, totalFrames * 2);

    // Find max frames for buffer
    int maxFrames = 0;
    for(int i=0; i<totalNotes; i++){
        int frames = (int)(mario_theme[i].duration * SAMPLE_RATE);
        if(frames > maxFrames) maxFrames = frames;
    }

    int16_t *buffer = malloc(sizeof(int16_t) * maxFrames);
    if(!buffer){ perror("malloc"); return 1; }

    // Generate and write all notes
    for(int n=0; n<totalNotes; n++){
        Note note = mario_theme[n];
        int frames = (int)(note.duration * SAMPLE_RATE);
        generate_wave(buffer, frames, note.freq);
        fwrite(buffer, sizeof(int16_t), frames, wav);
    }

    free(buffer);
    fclose(wav);
    printf("Mario theme saved to mario.wav - play it in Windows!\n");
    return 0;
}