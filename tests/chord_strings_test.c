#define main chord_player_suite_main
#include "chord_player_test.c"
#undef main
#include <time.h>

static void view(Inst *track,char *text){assert(API.get_param(track,"chord_strings_view",text,256)>0);}
static long nanos(void){
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC,&now);
    return now.tv_sec*1000000000L+now.tv_nsec;
}
static int compare_time(const void *left,const void *right){
    long first=*(const long *)left,second=*(const long *)right;
    return (first>second)-(first<second);
}
int main(void){
    Inst *track=fixture();
    char text[256];
    API.set_param(track,"chord_mode","Off");
    API.set_param(track,"arp_playback","Together");
    API.set_param(track,"boundary_buffer_ms","0 ms");
    API.set_param(track,"chord_form","Follow Detected");
    API.set_param(track,"chord_inversion","Root");
    API.set_param(track,"chord_register","0");
    view(track,text);assert(!strcmp(text,"choose"));
    API.set_param(track,"content_map","Chord Strings");
    view(track,text);assert(!strcmp(text,"hs1,60,64,67,71,72,76,79,83,84,88,91,95,96,100,103,107"));
    int voiced[]={55,60,67,76};
    for(int source=0;source<128;source++){
        int pitch=hb_string_pitch(voiced,4,source);
        assert(pitch>=0&&pitch<128&&mod12(pitch)==mod12(voiced[source%4]));
        if(source>=54&&source<69)assert(hb_string_pitch(voiced,4,source+1)>pitch);
    }
    API.set_param(track,"chord_inversion","First");
    view(track,text);assert(!strncmp(text,"hs1,64,67,71,72,",16));
    API.set_param(track,"chord_inversion","Root");
    char state[65536];API.get_param(track,"state",state,sizeof(state));
    API.set_param(track,"content_map","Free");API.set_param(track,"state",state);
    assert(track->content_map==HB_CONTENT_STRINGS);
    for(int travel=0;travel<2;travel++){
        API.set_param(track,"retrigger_held",travel?"On":"Off");
        uint8_t major[]={60,64,67,71},minor[]={60,63,67,70};
        hb_commit_observed_harmony(hb_infer_harmony(major,4));
        for(int source=60;source<64;source++)midi(track,1,source);
        advance(track,20,64);
        int start=render_count;
        for(int repeat=0;repeat<7;repeat++){
            hb_commit_observed_harmony(hb_infer_harmony(repeat%2?major:minor,4));
            advance(track,20,64);
        }
        if(!travel)assert(render_count==start);
        else {
            assert(render_count>start);
            for(int index=start;index<render_count;index++)assert(rendered[index][2]!=60&&rendered[index][2]!=67);
        }
        for(int source=60;source<64;source++)midi(track,0,source);
        advance(track,20,64);
        int balance[128]={0};
        for(int index=0;index<render_count;index++){
            int status=rendered[index][1]&240;
            if(status==0x80||status==0x90)balance[rendered[index][2]]+=(status==0x90&&rendered[index][3])?1:-1;
        }
        for(int pitch=0;pitch<128;pitch++)assert(balance[pitch]==0);
    }
    long samples[1000];volatile int checksum=0;
    for(int batch=0;batch<1000;batch++){
        long start=nanos();
        for(int source=60;source<76;source++)checksum+=hb_map_follower_note_now(track,source);
        samples[batch]=nanos()-start;
    }
    qsort(samples,1000,sizeof(*samples),compare_time);
    printf("16 string resolutions, ns: median %ld, p99 %ld, max %ld (checksum %d)\n",samples[500],samples[989],samples[999],checksum);
    API.destroy_instance(track);
    puts("Chord Strings: voiced layout, MIDI limits, state, ring, common tones and paired releases pass");
}
