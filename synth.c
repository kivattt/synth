void synth_process_block(float* out /* interleaved L,R,L,R */, int num_samples) {
	for (int i = 0; i < num_samples; i++) {
		*out++ = rand() / (float)RAND_MAX;
		*out++ = 0.0;
	}
}
