#include "daisy_seed.h"

using namespace daisy;

#define BUTTON_UPDATE_RATE 100
#define SPEAKER_DUTY_CYCLE 0.5

DaisySeed hw;
PWMHandle pwm;

Switch b0, b1, b2, b3, b4;

int sustain;

constexpr float NOTE_C4 = 261.63f;
constexpr float NOTE_D4 = 293.66f;
constexpr float NOTE_E4 = 329.63f;
constexpr float NOTE_F4 = 349.23f;
constexpr float NOTE_G4 = 392.00f;

/**
 * Sets the tone of the speaker and the duty cycle.
 * 
 * @param freq frequency used to set the period of the passive speaker to play a specific tone
 * @param dutyCycle sets the duty cycle for the pwm driver used for the speaker
 * @param pwm pointer to the speaker hardware
 */
void setTone(float freq, float dutyCycle, PWMHandle* pwm)
{
	// if the frequency/duty cycle is 0 or below, then mute the speaker
	if (freq <= 0.0f || dutyCycle <= 0.0f)
	{
		(*pwm).Channel4().Set(0.0f);
		return;
	}

	// set the period by using the idea that period is the recipricol of frequency
	(*pwm).SetPeriod(static_cast<u_int32_t>(1000000 / freq));
	(*pwm).Channel4().Set(dutyCycle);
}

/** @brief setup function for DaisySeed3. IGNORE */
void AudioCallback(AudioHandle::InputBuffer in, AudioHandle::OutputBuffer out, size_t size)
{
	for (size_t i = 0; i < size; i++)
	{
		out[0][i] = in[0][i];
		out[1][i] = in[1][i];
	}
}

int main(void)
{
	// initialization for the DaisySeed3 hardware
	hw.Init();
	hw.SetAudioBlockSize(4); // number of samples handled per callback
	hw.SetAudioSampleRate(SaiHandle::Config::SampleRate::SAI_48KHZ);
	hw.StartAudio(AudioCallback);

	PWMHandle::Config config;
	config.periph = PWMHandle::Config::Peripheral::TIM_3; // uses Timer3 as the main pwm pin
	config.prescaler = 199; // set to 199 so the internal clock will be downscaled from 200MHz to 1MHz
	config.period = 1000; // initializes period to 100
	pwm.Init(config);

	PWMHandle::Channel::Config channel;
	channel.pin = seed::D17; // tells seed to look at pin D17 for pwm
	pwm.Channel4().Init(channel);

	// for each button, set up as a regular toggle, with voltage high representing logic high, and no internal pull up/down resistor 
	// beacuse an external pull down resistor is being used
	b0.Init(seed::D0, BUTTON_UPDATE_RATE, Switch::TYPE_MOMENTARY, Switch::POLARITY_NORMAL, GPIO::Pull::NOPULL);
	b1.Init(seed::D1, BUTTON_UPDATE_RATE, Switch::TYPE_MOMENTARY, Switch::POLARITY_NORMAL, GPIO::Pull::NOPULL);
	b2.Init(seed::D2, BUTTON_UPDATE_RATE, Switch::TYPE_MOMENTARY, Switch::POLARITY_NORMAL, GPIO::Pull::NOPULL);
	b3.Init(seed::D3, BUTTON_UPDATE_RATE, Switch::TYPE_MOMENTARY, Switch::POLARITY_NORMAL, GPIO::Pull::NOPULL);
	b4.Init(seed::D4, BUTTON_UPDATE_RATE, Switch::TYPE_MOMENTARY, Switch::POLARITY_NORMAL, GPIO::Pull::NOPULL);

	// Rings the speaker and blinks the led to show it turned on
	hw.SetLed(true);
	setTone(NOTE_C4, SPEAKER_DUTY_CYCLE, &pwm);
	System::Delay(500);
	hw.SetLed(false);
	setTone(0.0f, 0.0f, &pwm);

	while(1) 
	{
		// clears the debouncing of each button
		b0.Debounce();
		b1.Debounce();
		b2.Debounce();
		b3.Debounce();
		b4.Debounce();

		// if a button is pressed, play its corresponding note and sustane it for a brief period
		if (b0.Pressed()) {
			hw.SetLed(true);
			setTone(NOTE_C4, SPEAKER_DUTY_CYCLE, &pwm);
			sustain = 70;
		} else if (b1.Pressed()) {
			hw.SetLed(true);
			setTone(NOTE_D4, SPEAKER_DUTY_CYCLE, &pwm);
			sustain = 70;
		} else if (b2.Pressed()) {
			hw.SetLed(true);
			setTone(NOTE_E4, SPEAKER_DUTY_CYCLE, &pwm);
			sustain = 70;
		} else if (b3.Pressed()) {
			hw.SetLed(true);
			setTone(NOTE_F4, SPEAKER_DUTY_CYCLE, &pwm);
			sustain = 70;
		} else if (b4.Pressed()) {
			hw.SetLed(true);
			setTone(NOTE_G4, SPEAKER_DUTY_CYCLE, &pwm);
			sustain = 70;
		}

		// once sustain has reached 0, then mute speaker
		if (sustain > 0) {
			sustain -= 10;
			if(sustain <= 0) {
                setTone(0.0f, 0.0f, &pwm); // Turn speaker off
                hw.SetLed(false);
            }
		}

		// delay system hardware to let system catch up
		System::Delay(10);
	}
}