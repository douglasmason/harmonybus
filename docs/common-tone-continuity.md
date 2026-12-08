# Keep common tones ringing in held Auto Chords

On a follower playing Auto Chords, set **Arp Playback → Together** and **Retrigger Held → Preserve Common**. Hold a chord and change the conductor from C major to Csus4. E releases and F attacks. C and G keep their original envelopes, even on a slow-attack pad.

| Retrigger Held | What you hear when the conductor changes |
| --- | --- |
| Off | The chord you are holding continues until release. |
| On | The held Auto Chord rearticulates its voicing. |
| Preserve Common | In Together playback, voices that keep the same MIDI pitch and channel ring through. Only departing and arriving voices articulate. |

Pressing a new pad still gives a fresh attack. Strum, arp, baked rhythm and rhythmic gates keep their own articulation. Chord Strings already preserves a voice whose source string maps to the same pitch with Retrigger Held on. This option extends continuity to the simultaneous voices of a held Auto Chord.

Old sets keep their Off or On setting. The existing chord owner compares the old and new set of pitches and uses its bounded output queue to deliver the difference.
