#include <Arduino.h>
#include <Adafruit_TinyUSB.h>
#include <MIDI.h>
#include <I2S.h>
#include <Heavy_MIDItoSine.hpp>

#define HV_HASH_NOTEIN          0x67E37CA3
#define HV_HASH_CTLIN           0x41BE0f9C
#define HV_HASH_POLYTOUCHIN     0xBC530F59
#define HV_HASH_PGMIN           0x2E1EA03D
#define HV_HASH_TOUCHIN         0x553925BD
#define HV_HASH_BENDIN          0x3083F0F7
#define HV_HASH_MIDIIN          0x149631bE
#define HV_HASH_MIDIREALTIMEIN  0x6FFF0BCF

#define HV_HASH_NOTEOUT         0xD1D4AC2
#define HV_HASH_CTLOUT          0xE5e2A040
#define HV_HASH_POLYTOUCHOUT    0xD5ACA9D1
#define HV_HASH_PGMOUT          0x8753E39E
#define HV_HASH_TOUCHOUT        0x476D4387
#define HV_HASH_BENDOUT         0xE8458013
#define HV_HASH_MIDIOUT         0x6511DE55
#define HV_HASH_MIDIOUTPORT     0x165707E4

// USB MIDI object
Adafruit_USBD_MIDI usb_midi;

// Create a new instance of the Arduino MIDI Library,
// and attach usb_midi as the transport.
MIDI_CREATE_INSTANCE(Adafruit_USBD_MIDI, usb_midi, MIDI);

// MIDI interrupt declarations
void handleNoteOn(byte channel, byte pitch, byte velocity);
void handleNoteOff(byte channel, byte pitch, byte velocity);

#define SAMPLE_RATE 384000
#define BUFFER_SIZE 64

// I2S audio out
I2S i2s;
float samples[2 * BUFFER_SIZE];

//#define PRINT_DEBUG_MIDI Serial1 

// Heavy
Heavy_MIDItoSine* hv;
bool heavy_init = false;

static void sendHook(HeavyContextInterface *c, const char *receiverName, uint32_t receiverHash, const HvMessage * m);

void setup() {
  // Manual begin() is required on core without built-in support e.g. mbed rp2040
  if (!TinyUSBDevice.isInitialized()) {
    TinyUSBDevice.begin(0);
  }

  //Serial.begin(115200);

  //usb_midi.setStringDescriptor("TinyUSB MIDI");

  // Initialize MIDI, and listen to all MIDI channels
  // This will also call usb_midi's begin()
  MIDI.begin(MIDI_CHANNEL_OMNI);
  MIDI.turnThruOff();

  // If already enumerated, additional class driverr begin() e.g msc, hid, midi won't take effect until re-enumeration
  if (TinyUSBDevice.mounted()) {
    TinyUSBDevice.detach();
    delay(10);
    TinyUSBDevice.attach();
  }

  // Attach the handleNoteOn function to the MIDI Library. It will
  // be called whenever the Bluefruit receives MIDI Note On messages.
  MIDI.setHandleNoteOn(handleNoteOn);

  // Do the same for MIDI Note Off messages.
  MIDI.setHandleNoteOff(handleNoteOff);

  Serial.begin(115200);

  while (!heavy_init) ; // do nothing until heavy is initialized

  delay(100);

  hv->setSendHook(sendHook);

  #ifdef PRINT_DEBUG_MIDI
  //Debug.setTX(0);
  //Debug.setRX(1);
  PRINT_DEBUG_MIDI.begin();
  delay(10);
  //Debug.printf("sample rate: %f\n", sample_rate);
  PRINT_DEBUG_MIDI.printf("Core 0 initialized\n");
  #endif
}

void loop() {
  #ifdef TINYUSB_NEED_POLLING_TASK
  // Manual call tud_task since it isn't called by Core's background
  TinyUSBDevice.task();
  #endif

  // not enumerated()/mounted() yet: nothing to do
  if (!TinyUSBDevice.mounted()) {
    return;
  }
  
  // read any new MIDI messages
  MIDI.read();
}

// MIDI Read
void handleNoteOn(byte channel, byte pitch, byte velocity) {
  hv->sendMessageToReceiverV(HV_HASH_NOTEIN, 0.0, "fff", float(pitch), float(velocity), float(channel));

  #ifdef DEBUG_PORT
  // Log when a note is pressed.
  PRINT_DEBUG_MIDI.print("Note on: channel = ");
  PRINT_DEBUG_MIDI.print(channel);

  PRINT_DEBUG_MIDI.print(" pitch = ");
  PRINT_DEBUG_MIDI.print(pitch);

  PRINT_DEBUG_MIDI.print(" velocity = ");
  PRINT_DEBUG_MIDI.println(velocity);
  #endif
}

void handleNoteOff(byte channel, byte pitch, byte velocity) {
  hv->sendMessageToReceiverV(HV_HASH_NOTEIN, 0.0, "fff", float(pitch), 0.f, float(channel));

  #ifdef PRINT_DEBUG_MIDI
  // Log when a note is released.
  PRINT_DEBUG_MIDI.print("Note off: channel = ");
  PRINT_DEBUG_MIDI.print(channel);

  PRINT_DEBUG_MIDI.print(" pitch = ");
  PRINT_DEBUG_MIDI.print(pitch);

  PRINT_DEBUG_MIDI.print(" velocity = ");
  PRINT_DEBUG_MIDI.println(velocity);
  #endif
}

// MIDI Send
void HandleMidiSend(uint32_t sendHash, const HvMessage *m)
{
  switch(sendHash){
    case HV_HASH_NOTEOUT: // __hv_noteout
    {
      uint8_t note = hv_msg_getFloat(m, 0);
      uint8_t velocity = hv_msg_getFloat(m, 1);
      uint8_t ch = hv_msg_getFloat(m, 2);
      ch %= 16;  // drop any pd "ports"

      if (velocity > 0){
        MIDI.sendNoteOn(note, velocity, ch);
      } else {
        MIDI.sendNoteOff(note, 0, ch);
      }

      break;
    }
    case HV_HASH_POLYTOUCHOUT:
    {
      uint8_t value = hv_msg_getFloat(m, 0);
      uint8_t note = hv_msg_getFloat(m, 1);
      uint8_t ch = hv_msg_getFloat(m, 2);
      ch %= 16; // drop any pd "ports"

      MIDI.sendAfterTouch(note, value, ch);

      break;
    }
    case HV_HASH_CTLOUT:
    {
      uint8_t value = hv_msg_getFloat(m, 0);
      uint8_t cc = hv_msg_getFloat(m, 1);
      uint8_t ch = hv_msg_getFloat(m, 2);
      ch %= 16;

      MIDI.sendControlChange(cc, value, ch);

      break;
    }
    case HV_HASH_PGMOUT:
    {
      uint8_t pgm = hv_msg_getFloat(m, 0);
      uint8_t ch = hv_msg_getFloat(m, 1);
      ch %= 16;

      MIDI.sendProgramChange(pgm, ch);

      break;
    }
    case HV_HASH_TOUCHOUT:
    {
      uint8_t value = hv_msg_getFloat(m, 0);
      uint8_t ch = hv_msg_getFloat(m, 1);
      ch %= 16;

      MIDI.sendAfterTouch(value, ch);

      break;
    }
    case HV_HASH_BENDOUT:
    {
      uint16_t value = hv_msg_getFloat(m, 0);
      uint8_t ch = hv_msg_getFloat(m, 1);
      ch %= 16;

      MIDI.sendPitchBend(value, ch);

      break;
    }
    // not functional yet
    // case HV_HASH_MIDIOUT: // __hv_midiout
    // {
    //   if (midiOutCount == 0 ) {
    //     uint8_t midiOutData[3];
    //   }

    //   midiOutData[midiOutCount] = hv_msg_getFloat(m, 0);

    //   if (midiOutCount < 2) {
    //     midiOutCount++;
    //     break;
    //   }

    //   HandleMidiOut(midiOutData, 3);
    //   midiOutCount = 0;
    //   break;
    // }
    default:
      break;
  }
}

/** Receives messages from PD and writes them to the appropriate
 *  index in the `output_data` array, to be written later.
 */
static void sendHook(HeavyContextInterface *c, const char *receiverName, uint32_t receiverHash, const HvMessage * m)
{
  HandleMidiSend(receiverHash, m);
}

void setup1() {

  // I2s
  i2s = I2S(OUTPUT);
  i2s.setBCLK(12);
  i2s.setDOUT(14);
  i2s.setBitsPerSample(32);
  i2s.setBuffers(2, BUFFER_SIZE);
  i2s.begin(SAMPLE_RATE);
  //i2s.setSysClk(SAMPLE_RATE);


  // Heavy
  //delay(100);
  hv = new Heavy_MIDItoSine(SAMPLE_RATE, 10, 2, 2);
  heavy_init = true;
  //hv = new Heavy_MIDItoSine(SAMPLE_RATE, 10, 2, 2);
  //double sample_rate = hv->getSampleRate();

  hv->sendFloatToReceiver(hv_string_to_hash("attack"), 10.0f);
  

  #ifdef PRINT_DEBUG_MIDI
  delay(100);
  //Debug.printf("sample rate: %f\n", sample_rate);
  PRINT_DEBUG_MIDI.printf("Core 1 initialized. Starting Pink Noise!\n");
  #endif
}

void loop1() {
  hv->processInlineInterleaved(NULL, samples, BUFFER_SIZE);

  for (uint32_t i = 0; i < BUFFER_SIZE; i++) {
    
    int32_t left = INT32_MAX * samples[2*i];//INT32_MAX * sin(i/(BUFFER_SIZE-1.0f) * TWO_PI); //INT32_MAX * samples[2*i];
    int32_t right = INT32_MAX * samples[2*i+1];//INT32_MAX * sin(2*i/(BUFFER_SIZE-1.0f) * TWO_PI); //INT32_MAX * samples[2*i+1];
    i2s.write32(left, right);
  }

  #ifdef PRINT_DEBUG_MIDI
  //Debug.println("Loop core 1\n");
  #endif
}
