# Chord Strings

On a follower, set **Follower Content → Chord Strings**. Choose **Chord Mode → Off**, **Arp Playback → Together** and an ungated rhythm for single plucks. Use the follower’s chord form, inversion, range, Voice Rotate and Spread to shape the strings. **Follow Detected** uses the conductor’s detected chord tones. The source can be a Move pad, Launchpad pad, external keyboard, recorded clip, or the Movy Remote UI harp.

With a root-position Cmaj7, source MIDI notes 60–67 play C4, E4, G4, B4, C5, E5, G5 and B5. A chromatic pad row sweeps consecutive voices. Lower source keys address lower registers. An open voicing repeats at the first octave above its highest voice, preserving its spacing. At the limits of MIDI the string folds by octaves. Until there is a valid chord, the ordinary physical keys pass their transposed pitch. The Remote UI waits for a chord.

Set **Retrigger Held → Off** to let old strings ring as the next chord arrives. Set **On** to retain each held string's index and move it to the new voicing. A common pitch at the same index stays sounding. A changed pitch uses the follower's paired release and attack. The existing follower queue owns timing and recording. Independent polyphonic portamento would require a separately addressable destination voice.

The read-only `chord_strings_view` query returns the sixteen pitches beginning at source 60, or a short setup status. Views read it on demand. Displaying the harp never sends MIDI. Existing clips retain their source keys, so changing follower content intentionally changes how those clips play.
