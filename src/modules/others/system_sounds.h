#ifndef __BRUCE_SYSTEM_SOUNDS_H__
#define __BRUCE_SYSTEM_SOUNDS_H__

/*
 * Short, chirpy "Flipper Zero"-style buzzer feedback for UI/system events.
 *
 * These are intentionally tiny and (mostly) non-blocking: they are meant to
 * run inline with menu navigation, scanning loops, etc. without adding any
 * noticeable delay.
 *
 * All of them are gated by bruceConfig.systemSoundsEnabled (the new
 * "System sounds" toggle in Config > Audio Config), on top of the existing
 * master bruceConfig.soundEnabled switch that _tone() already honors.
 */

// Menu cursor moved (Up/Down/Prev/Next) - tiny neutral "tick"
void soundSystemNavigate();

// An item was selected/confirmed (SEL button)
void soundSystemConfirm();

// Leaving a menu / going back (ESC button)
void soundSystemBack();

// Generic "can't do that" / invalid action feedback
void soundSystemError();

// Short positive jingle: attack/scan finished, file saved, action succeeded
void soundSystemSuccess();

// Device power-on jingle, played at boot when no custom boot sound/file is set
void soundSystemBoot();

// Device power-off jingle - mirror of soundSystemBoot(), played right before the
// device actually powers down / restarts / deep-sleeps
void soundSystemShutdown();

// A WiFi AP / BLE device / RF signal / tag was found or is being tracked
// (used by the RSSI tracker and by scan "hit" events)
void soundSystemFound();

#endif
