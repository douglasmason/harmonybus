/* A chromatic source key addresses one voice of the follower's voicing.
   Source 60 is the lowest voice. Each cycle starts above the preceding
   voicing, including when spread or octave doubling spans several octaves. */
static int hb_string_voicing(Inst *instance, hb_harmony_t harmony, int *notes){
    if(!harmony.valid)return 0;
    int anchor=60+harmony.root_pc;
    hb_cp_config config=hb_chord_config_at(instance,anchor,hb_motion_position(instance),hb_motion_condition_position());
    config.mode=2;
    unsigned scale=harmony.intent_scale?harmony.intent_scale:hb_follower_scale_target(instance,harmony).pitch_mask;
    int count=hb_cp_voice_semantic(config,anchor,harmony.root_pc,hb_harmony_chord_mask(harmony),scale,notes,0);
    if(count>0){
        hb_player_voice_operations(instance,notes,count);
        hb_cp_sort(notes,count);
    }
    return count;
}
static int hb_string_pitch(const int *notes,int count,int source){
    int offset=source-60,voice=offset%count;
    if(voice<0)voice+=count;
    int span=12*(1+(notes[count-1]-notes[0])/12);
    int pitch=notes[voice]+span*((offset-voice)/count);
    /* Preserve the voice's pitch class at the MIDI limits. */
    if(pitch<0)return mod12(pitch);
    if(pitch>127)return 127-mod12(127-pitch);
    return pitch;
}
static int hb_map_string(Inst *instance,hb_harmony_t harmony,int source){
    int notes[HB_CP_VOICES];
    int count=hb_string_voicing(instance,harmony,notes);
    return count?hb_string_pitch(notes,count,source):hb_cp_clamp(source+g_bus.global_transpose,0,127);
}
/* Read only on demand. One voicing calculation labels the whole touch strip. */
static int hb_string_view(Inst *instance,char *buffer,int length){
    if(instance->role!=1)return snprintf(buffer,length,"follower");
    if(instance->content_map!=HB_CONTENT_STRINGS)return snprintf(buffer,length,"choose");
    if(hb_cp_enabled(&instance->player))return snprintf(buffer,length,"layered");
    int notes[HB_CP_VOICES];
    int count=hb_string_voicing(instance,hb_key_harmony(instance,hb_render_harmony(instance)),notes);
    if(!count)return snprintf(buffer,length,"waiting");
    int written=snprintf(buffer,length,"hs1");
    for(int source=60;source<76&&written>=0&&written<length;source++)
        written+=snprintf(buffer+written,(size_t)(length-written),",%d",hb_string_pitch(notes,count,source));
    return written>=length?-1:written;
}
