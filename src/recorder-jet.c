#include "recorder-jet.h"

void init_recorder_jet(RecorderJet *jet, float window_width_m, float sample_rate)
{
	jet->delay_buf = buf;
	jet->delay_len = buf_len;
	jet->write_idx = 0;
	jet->prev_bore_in = 0.0f;
	jet->dc_state = 0.0f;
	jet->rng = 22222u;
	jet->window_width_m = window_width_m;
	jet->sample_rate = sample_rate;
}

// > That is a Linear Congruential Generator (LCG)—specifically, the classic 32-bit LCG popularized by the book Numerical Recipes.
// Fast white noise helper (-1.0f to +1.0f)
static inline float next_noise(RecorderJet *jet)
{
	jet->rng = jet->rng * 1664525u + 1013904223u;
	return ((float)(jet->rng >> 8) / 8388608.0f) - 1.0f;
}

// Linear interpolation read from the jet delay line
static inline float read_jet_delay(const RecorderJet *jet, float delay_samples)
{
	if (delay_samples < 1.0f)
		delay_samples = 1.0f;
	if (delay_samples >= (float)(jet->delay_len - 1))
		delay_samples = (float)(jet->delay_len - 2);

	float read_pos = (float)jet->write_idx - delay_samples;
	if (read_pos < 0.0f)
		read_pos += (float)jet->delay_len;

	int idx0 = (int)read_pos;
	int idx1 = (idx0 + 1) % jet->delay_len;
	float frac = read_pos - (float)idx0;

	return jet->delay_buf[idx0] * (1.0f - frac) + jet->delay_buf[idx1] * frac;
}

// Computes the pressure wave injected into the top of the bore at the labium
float compute_recorder_jet(RecorderJet *jet, float bore_up_in, float blow_pressure)
{
	// 1. Acoustic flow at the open window deflects the emerging air jet
	// At an open window, acoustic velocity is roughly proportional to bore pressure + derivative
	float acoustic_flow = bore_up_in - 0.5f * jet->prev_bore_in;
	jet->prev_bore_in = bore_up_in;

	// 2. Jet convection delay decreases as you blow harder (faster air jet = shorter travel time)
	// Typical window distance (~4 mm) at 15-30 m/s is ~6 to 15 samples at 48 kHz
	// window_width_m: physical distance from windway exit to labium (e.g., 0.004f for 4 mm)
	float jet_speed = 22.0f * sqrtf(fmaxf(blow_pressure, 0.01f));
	float base_delay = (jet->window_width_m / jet_speed) * jet->sample_rate;

	// Push current acoustic deflection into the jet convection line
	jet->delay_buf[jet->write_idx] = acoustic_flow;
	float deflected_jet = read_jet_delay(jet, base_delay);
	jet->write_idx = (jet->write_idx + 1) % jet->delay_len;

	// 3. Turbulent breath noise scaled by blowing pressure (creates chiff & airiness)
	float noise = next_noise(jet) * (0.03f * blow_pressure);

	// 4. Non-linear jet-labium interaction (tanh models smooth saturation across the edge)
	// Gain factor (~2.5f) controls how easily the jet locks into oscillation
	float jet_drive = tanhf(2.5f * (deflected_jet + noise));

	// Scale by blowing pressure (energy source)
	float raw_out = 0.35f * blow_pressure * jet_drive;

	// 5. DC blocker (essential: prevents asymmetric jet flow from inflating bore DC pressure)
	float out = raw_out - jet->dc_state;
	jet->dc_state = raw_out - 0.995f * out;

	return out;
}
