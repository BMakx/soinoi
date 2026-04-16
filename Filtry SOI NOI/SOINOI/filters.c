#include <csl.h>
#include <csl_irq.h>

#include <math.h>
#include <stdint.h>
#define PI 3.1415926535897932384626433832795028841971693993751058209

float a[5];
float b[128];
int M;

float x[8192];
int p=0;

/*
 * 5 kHz lowpass FIR filter @ 48 kHz sampling rate.
 * 51-tap Hamming-windowed sinc design, Q15 coefficients.
 * Passband: 0-4 kHz (~flat), -6 dB at 5 kHz, >55 dB stopband attenuation.
 */
#define NUM_TAPS 51

const int16_t h[NUM_TAPS] = {
      -20,      0,     26,     51,     63,     44,    -15,   -101,
     -178,   -194,   -106,     87,    325,    494,    470,    184,
     -326,   -887,  -1229,  -1075,   -248,   1228,   3104,   4958,
     6319,   6818,   6319,   4958,   3104,   1228,   -248,  -1075,
    -1229,   -887,   -326,    184,    470,    494,    325,     87,
     -106,   -194,   -178,   -101,    -15,     44,     63,     51,
       26,      0,    -20
};

Int16 delay_line[2][NUM_TAPS];
uint16_t current_index[2] = {0, 0};




void reset_ab()
{
	int i;
	for(i=0;i<128;i++)
		b[i]=0;
	for(i=0;i<5;i++)
		a[i]=0;
}
void reset_x()
{
	int i=0;
	for(i=0;i<8192;i++)
		x[i]=0;
}


void IIR4th(double fs,double fc)
{
	double a1[3], a2[3], b1[3], b2[3];
	double wc, K, MM, c, d;
	int i,j;
	K=2*fs;  wc=2*PI*fc;	c=wc*wc;   d=-2.0*wc*cos(PI*5.0/8.0);
	MM=K*K+d*K+c;
	b1[0]=c/MM;	b1[1]=2*c/MM;  b1[2]=c/MM;
	a1[0]=1; a1[1]=(2*c-2*K*K)/MM; a1[2]=(K*K-d*K+c)/MM;

	d=-2.0*wc*cos(PI*7.0/8.0);
	MM=K*K+d*K+c;
	b2[0]=c/MM;	b2[1]=2*c/MM;  b2[2]=c/MM;
	a2[0]=1; a2[1]=(2*c-2*K*K)/MM; a2[2]=(K*K-d*K+c)/MM;
	reset_ab();
	for(i=0;i<3;i++)
		for(j=0;j<3;j++)
		{
			a[i+j]+=a1[i]*a2[j];
			b[i+j]+=b1[i]*b2[j];
		}
	reset_x();

}

void sincfilter(float fs, float fc, int N)
{
	int i,h;
	float f0,s;
	M=N;
	h=(N-1)>>1;
	f0=fc/fs;
	s=0;
	for(i=0;i<N;i++)
	{
		b[i]=0.42-0.5*cos(2*PI*i/(N-1))+0.08*cos(4*PI*i/(N-1));
		if(i==h)
			b[i]*=1.0;
		else
			b[i]*=sin(2.0*PI*(i-h)*f0)/2.0/PI/f0/(i-h);
		s+=b[i];
	}
	for(i=0;i<N;i++)
		b[i]/=s;
	reset_x();
}


Int16 FIR(Int16 new_sample, int ch)
{
	int32_t accumulator = 0;
	uint16_t buffer_idx;
	uint16_t i;

	delay_line[ch][current_index[ch]] = new_sample;
	buffer_idx = current_index[ch];

	for (i = 0; i < NUM_TAPS; i++) {
		accumulator += (int32_t)h[i] * (int32_t)delay_line[ch][buffer_idx];

		if (buffer_idx == 0) {
			buffer_idx = NUM_TAPS - 1;
		} else {
			buffer_idx--;
		}
	}

	current_index[ch]++;
	if (current_index[ch] >= NUM_TAPS) {
		current_index[ch] = 0;
	}

	return (Int16)(accumulator >> 15);
}

float IIR(float xx)
{
	return xx;
}
float echo(float xx)
{
	return xx;
}

