# Retrospective motif drafts

HarmonyBus 0.2.329 accepts pitched note groups from Movy's retrospective Capture in the existing Play Motif editor. The draft reserves a free user slot. Its default anchor is the last attack. Select a note step and use Anchor to choose another. Done saves and assigns the new motif to the current operation lane. Cancel discards the draft. Opening a phrase leaves the previously assigned motif available.

The import uses the motif's existing 24 units per beat, group velocities, rests, and polyphonic step format. The first voice of the selected anchor supplies the reference pitch. Imported notes transpose by chromatic interval and begin with chord construction off. This keeps a captured chord's voicing when the lane triggers the motif on another root. The player can author a relative operation in the existing step editor.

The input is validated before reserving a slot. Truncated input, occupied banks, unavailable lanes, and an active draft leave the library intact. Persistence and playback use the regular motif format.
