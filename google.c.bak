#include <stddef.h>

typedef struct
{
	float *buf_plus;  // Right-going wave (upstream -> downstream)
	float *buf_minus; // Left-going wave (downstream -> upstream)
	int length;		  // Delay in samples (physical distance / c * fs)
	int write_idx;
} BoreSegment;

typedef struct
{
	// Filter coefficients & state
	float r0;		// Base reflection coeff: -Z0 / (Z0 + 2*Zh_closed)
	float coeff_b0; // Filter feedforward
	float coeff_a1; // Filter feedback (pole)
	float state;	// 1-pole filter memory (z^-1)
	float prev_rad; // Differentiator memory for radiation output
	float openness; // 0.0 (closed) to 1.0 (open)
} ToneHoleJunction;

typedef struct
{
	float coeff_b0;		// 1-pole low-pass feedforward
	float coeff_a1;		// 1-pole low-pass feedback
	float filter_state; // 1-pole filter memory
	float prev_rad;		// Differentiator memory for radiation output
	float openness;		// 0.0f (rigid closed wall) to 1.0f (open end)
} Boundary2Port;

// Takes the incident wave p_in, writes the reflected wave to *p_out, and returns radiated pressure
float process_boundary_2port(Boundary2Port *b, float p_in, float *p_out)
{
	// 1. Open-end reflection (1-pole low-pass with phase inversion)
	float p_lp = b->coeff_b0 * p_in - b->coeff_a1 * b->filter_state;
	b->filter_state = p_in + p_lp;
	float p_open_refl = -p_lp;

	// 2. Closed-end reflection (rigid wall, no phase inversion)
	float p_closed_refl = p_in;

	// 3. Interpolate between closed and open boundary conditions
	*p_out = (1.0f - b->openness) * p_closed_refl + b->openness * p_open_refl;

	// 4. Radiated sound pressure (1st-order differentiator on escaping flow)
	float flow_out = b->openness * (p_in + p_open_refl);
	float p_rad = flow_out - b->prev_rad;
	b->prev_rad = flow_out;

	return p_rad;
}

typedef struct
{
	float w_bore;			// 2 * Y0 / (2 * Y0 + Yh)
	float w_hole;			// 2 * Yh / (2 * Y0 + Yh)
	float p_chimney_ret;	// 1-sample delay returning from the chimney boundary
	Boundary2Port boundary; // 2-port boundary at the outer end of the hole
} Junction3Way;

float process_junction_3way(
	Junction3Way *j,
	float p_up_in,
	float p_down_in,
	float *p_down_out,
	float *p_up_out
)
{
	// 1. Pure algebraic 3-way scattering junction
	float p_j = j->w_bore * (p_up_in + p_down_in) + j->w_hole * j->p_chimney_ret;

	*p_up_out = p_j - p_up_in;
	*p_down_out = p_j - p_down_in;
	float p_chimney_out = p_j - j->p_chimney_ret;

	// 2. Delegate outer termination and radiation to the 2-port boundary
	return process_boundary_2port(&j->boundary, p_chimney_out, &j->p_chimney_ret);
}

float tick_recorder(
	BoreSegment *segs,	 // Array of (num_holes + 1) segments
	Junction3Way *holes, // Array of num_holes tone holes (including thumb hole)
	int num_holes,
	Boundary2Port *labium,	  // Top fipple window (openness = 1.0f)
	Boundary2Port *footjoint, // Bottom open end (openness = 1.0f)
	float blow_pressure		  // Dimensionless. 0: off. 1: full normal pressure. 1.5: overblowing, second octave

)
{
	float p_plus_next[num_holes + 1];
	float p_minus_next[num_holes + 1];
	float total_radiated = 0.0f;

	// 1. Top Boundary: Labium / Fipple Window (Index 0)
	float top_in = segs[0].buf_minus[segs[0].write_idx];
	float window_refl;
	total_radiated += process_boundary_2port(labium, top_in, &window_refl);
	p_plus_next[0] = window_refl + compute_recorder_jet(top_in, blow_pressure);

	// 2. Tone Hole Junctions (Unchanged)
	for (int i = 0; i < num_holes; i++)
	{
		float p_plus_in = segs[i].buf_plus[segs[i].write_idx];
		float p_minus_in = segs[i + 1].buf_minus[segs[i + 1].write_idx];

		total_radiated += process_junction_3way(
			&holes[i],
			p_plus_in,
			p_minus_in,
			&p_plus_next[i + 1],
			&p_minus_next[i]
		);
	}

	// 3. Bottom Boundary: Open Footjoint (Unchanged)
	float foot_in = segs[num_holes].buf_plus[segs[num_holes].write_idx];
	total_radiated += process_boundary_2port(footjoint, foot_in, &p_minus_next[num_holes]);

	// 4. Advance all delay lines (Unchanged)
	for (int i = 0; i <= num_holes; i++)
	{
		segs[i].buf_plus[segs[i].write_idx] = p_plus_next[i];
		segs[i].buf_minus[segs[i].write_idx] = p_minus_next[i];
		segs[i].write_idx = (segs[i].write_idx + 1) % segs[i].length;
	}

	return total_radiated;
}

#include <math.h>
#include <stdlib.h>

typedef struct
{
	float *delay_buf;
	int delay_len;
	int write_idx;
	float prev_bore_in;
	float dc_state;
	unsigned int rng;

	float window_width_m; // Physical windway-to-labium distance in meters (e.g., 0.004f)
	float sample_rate;	  // Audio sample rate in Hz (e.g., 48000.0f)
} RecorderJet;

void init_recorder_jet(RecorderJet *jet, float *buf, int buf_len, float window_width_m, float sample_rate)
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

#include <portmidi.h>
#include <stdio.h>

// Call this once per audio buffer (e.g., every 64 or 128 samples)
void poll_midi(PortMidiStream *stream, float *blow_pressure, float *hole_openness)
{
	PmEvent buffer[32];
	int count = Pm_Read(stream, buffer, 32);

	for (int i = 0; i < count; i++)
	{
		uint8_t status = Pm_MessageStatus(buffer[i].message) & 0xF0;
		uint8_t data1 = Pm_MessageData1(buffer[i].message);
		uint8_t data2 = Pm_MessageData2(buffer[i].message);

		if (status == 0x90 && data2 > 0)
		{
			// Note On: set fingering for note 'data1' and blow pressure from velocity
			*blow_pressure = ((float)data2 / 127.0f) * 1.2f;
			// set_recorder_fingering(hole_openness, data1);
		}
		else if (status == 0x80 || (status == 0x90 && data2 == 0))
		{
			// Note Off
			*blow_pressure = 0.0f;
		}
		else if (status == 0xB0 && data1 == 2)
		{
			// CC #2 (MIDI Breath Controller): maps 0-127 -> 0.0-1.5
			*blow_pressure = ((float)data2 / 127.0f) * 1.5f;
		}
	}
}
