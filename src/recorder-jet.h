#pragma once

typedef struct
{
	float *delay_buf;
	int delay_len;
	int write_idx;
	float prev_bore_in;
	float dc_state;
	unsigned int rng;

	float window_width_m; // Physical windway-to-labium distance in meters (e.g., 0.004f)
	float sample_rate;
} RecorderJet;

void init_recorder_jet(
	RecorderJet *jet,
	float *buf,
	int buf_len,
	float window_width_m,
	float sample_rate
);

float next_noise(RecorderJet *jet);

float read_jet_delay(const RecorderJet *jet, float delay_samples);

float compute_recorder_jet(RecorderJet *jet, float bore_up_in, float blow_pressure);
