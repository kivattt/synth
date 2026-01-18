#include <stdio.h>
#include <unistd.h> // read()
#include <stdlib.h>
#include "portaudio.h"

#include "synth.c"

#define SAMPLE_RATE 44100

typedef struct {
	// ...
} UserData;

static UserData userData;

static int my_callback(const void *inputBuffer, void *outputBuffer,
                       unsigned long bufferSize,
					   const PaStreamCallbackTimeInfo* timeInfo,
					   PaStreamCallbackFlags statusFlags,
					   void *userData
) {
	synth_process_block(outputBuffer, bufferSize);
	return 0;
}

int main() {
	PaStream *stream;
	PaError err;

	err = Pa_Initialize();
	if (err != paNoError) goto error;

	err = Pa_OpenDefaultStream(
		&stream,
		0, // no input channels
		2, // stereo output
		paFloat32, // 32-bit FP output
		SAMPLE_RATE,
		256, // buffer size
		my_callback,
		&userData
	);
	if (err != paNoError) goto error;

	err = Pa_StartStream(stream);
	if (err != paNoError) goto error;

	printf("Press enter to stop playback");
	fflush(stdout);
	char c;
	read(1, &c, 1);

	err = Pa_StopStream(stream);
	if (err != paNoError) goto error;

	err = Pa_CloseStream(stream);
	if (err != paNoError) goto error;

	Pa_Terminate();
	return err;

error:
	Pa_Terminate();
	return err;
}
