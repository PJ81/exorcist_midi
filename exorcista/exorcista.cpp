
#include <windows.h>
#include <iostream>
#include <mmeapi.h>
#include <synchapi.h>
#include <mmsyscom.h>

#pragma comment(lib, "winmm.lib")

HMIDIOUT device = nullptr;
int _note = 53;

//--------------------------------------------------
bool static sendMidiMessage(BYTE status, BYTE data1, BYTE data2) {
  DWORD message = static_cast<DWORD>(status) | (static_cast<DWORD>(data1) << 8) | (static_cast<DWORD>(data2) << 16);
  MMRESULT result = midiOutShortMsg(device, message);
  
  if (result != MMSYSERR_NOERROR) {
    std::cerr << "MIDI error: " << result << std::endl;
    return false;
  }
  return true;
}

//--------------------------------------------------
void static setInstrument(BYTE instrument) {
  // Program Change - Channel 1
  sendMidiMessage(0xC0, instrument, 0);
}

//--------------------------------------------------
void static playNote(BYTE note, BYTE velocity, DWORD dur = 100) {
  sendMidiMessage(0x90, note, velocity);
  Sleep(dur);
}

//--------------------------------------------------
void static stopNote(BYTE note) {
  // Note Off - Channel 1
  sendMidiMessage(0x80, note, 0);
}

//--------------------------------------------------
int main() {
  MMRESULT result = midiOutOpen(&device, MIDI_MAPPER, 0, 0, CALLBACK_NULL);

  if (result != MMSYSERR_NOERROR) {
    MessageBox(nullptr, L"Error opening MIDI Output...", L"MIDI", MB_OK);
    return 1;
  }

  setInstrument(0); // Acoustic Grand Piano

  BYTE notes[] = {
    76, 81, 76, 83, 76, 79, 81, 76, 84, 76, 86, 76, 83, 84, 76, // Parte 1 (15)
    83, 76, 81, 76, 83, 76, 79, 81, 76, 84, 76, 86, 76, 83, 84, 76  // Parte 2 (16)
  };

  int 
    totalNotes = sizeof(notes) / sizeof(BYTE), 
    nt = 0,
    duration = 190;
  BYTE 
    note,
    velocity,
    prevNote = 0;

  while (true) {
    note = notes[nt];

    // Toca a nota pedal (76) mais suave (75) e a melodia mais forte (105)
    velocity = (note == 76) ? 75 : 105;

    playNote(note, velocity, duration); // Se sua função aceitar velocity

    // Desliga a nota ANTERIOR só agora, criando um leve efeito de legato/pedal
    if (prevNote != 0) stopNote(prevNote);

    prevNote = note;

    if (++nt >= totalNotes) nt = 0;
  }
  midiOutClose(device);

  return 0;
}
