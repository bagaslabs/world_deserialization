/*
 * Growtopia world packet reader (NET_GAME_PACKET_SEND_MAP_DATA payload).
 *
 * This standalone C11 file validates/consumes the world stream and reports
 * tile metadata plus the exact raw bytes of each extra-data record.  Keeping
 * the extra bytes is useful when the caller wants to decode fields further.
 * All integers on the wire are little-endian.  Unknown extra types are fatal:
 * their size is not self-describing, so skipping them would corrupt all later
 * tile offsets.
 *
 * Build: cc -std=c11 -O2 -Wall -Wextra world_deserialisation.c -o world_deserialisation
 * Run:   world_deserialisation world_payload.bin
 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { const uint8_t *p; size_t n, at; const char *error; } Reader;
static int take(Reader *r, size_t n, const uint8_t **out) {
    if (n > r->n - r->at) { r->error = "truncated input"; return 0; }
    if (out) *out = r->p + r->at;
    r->at += n; return 1;
}
static int u8(Reader *r, uint8_t *v) { const uint8_t *p; if (!take(r,1,&p)) return 0; *v=p[0]; return 1; }
static int u16(Reader *r, uint16_t *v) { const uint8_t *p; if (!take(r,2,&p)) return 0; *v=(uint16_t)(p[0]|((uint16_t)p[1]<<8)); return 1; }
static int u32(Reader *r, uint32_t *v) { const uint8_t *p; if (!take(r,4,&p)) return 0; *v=(uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24); return 1; }
static int skip16str(Reader *r) { uint16_t n; return u16(r,&n) && take(r,n,NULL); }
static int repeat(Reader *r, uint32_t n, size_t each) { if (n > 1000000u || each && n > (r->n-r->at)/each) { r->error="invalid extra-data count"; return 0; } return take(r,(size_t)n*each,NULL); }

/* Consume one extra payload, not including the leading extra-type byte. */
static int extra(Reader *r, uint8_t t, uint16_t fg) {
    uint8_t a; uint16_t b; uint32_t n;
#define U8() do { if(!u8(r,&a)) return 0; } while(0)
#define U16() do { if(!u16(r,&b)) return 0; } while(0)
#define U32() do { if(!u32(r,&n)) return 0; } while(0)
#define SK(x) do { if(!take(r,(x),NULL)) return 0; } while(0)
#define STR() do { if(!skip16str(r)) return 0; } while(0)
    switch (t) {
    case 1: STR(); U8(); break;                         /* sign */
    case 2: STR(); U32(); break;                       /* door */
    case 3: U8(); U32(); U32(); U32(); repeat(r,n,4); U32(); SK(7); if(fg==5814) SK(16); break;
    case 4: U32(); U32(); break;                       /* seed */
    case 6: case 7: case 12: STR(); STR(); STR(); U32(); break;
    case 8: U8(); break;
    case 9: U32(); break;
    case 10: U8(); U8(); break;
    case 11: U32(); STR(); break;
    case 14: STR(); SK(44); break;                     /* mannequin */
    case 15: U8(); break;
    case 16: U8(); break;
    case 17: break;
    case 18: U8(); U8(); break;
    case 19: SK(36); break;                            /* phone booth */
    case 20: STR(); break;
    case 21: STR(); U32(); U32(); break;
    case 23: U32(); break;
    case 24: U32(); U32(); break;
    case 25: U32(); U32(); if(n%2) { r->error="odd fish-tank field count"; return 0; } repeat(r,n,4); break;
    case 26: SK(5); break;
    case 27: U32(); break;
    case 28: U32(); U32(); break;
    case 30: U32(); U32(); break;
    case 31: U8(); STR(); SK(1+1+1+1+1+1+4+4); break;
    case 32: U16(); repeat(r,b,4); break;
    case 33: STR(); break;
    case 34: break;
    case 35: U32(); STR(); break;
    case 36: STR(); SK(12); U32(); U32(); SK(n); break;
    case 37: STR(); U32(); U32(); U32(); repeat(r,n,4); break;
    case 38: U32(); break;
    case 39: U32(); break;
    case 40: U32(); break;
    case 41: U32(); break;
    case 42: SK(21); break;
    case 43: SK(16); break;
    case 44: U32(); U32(); U32(); repeat(r,n,4); break;
    case 45: break;
    case 47: STR(); U32(); U32(); break;
    case 48: STR(); SK(9); break;
    case 49: U32(); U32(); U32(); break;
    case 50: U32(); break;
    case 51: case 52: break;
    case 53: U32(); U32(); break;
    case 54: U16(); if (b%13) { r->error="storage-block byte length is not divisible by 13"; return 0; } repeat(r,b/13,13); break;
    case 55: SK(4); U32(); U32(); if(n>1000000u) { r->error="invalid oven ingredient count"; return 0; } repeat(r,n,8); SK(12); break;
    case 56: STR(); U32(); break;
    case 57: U32(); break;
    case 58: case 59: break;
    case 60: U32(); U32(); break;
    case 61: SK(24); break;
    case 62: SK(16); break;
    case 63: U32(); U32(); U32(); if(n>1000000u) { r->error="invalid cybot command count"; return 0; } repeat(r,n,9); break;
    case 65: SK(17); break;
    case 66: U32(); break;
    case 67: U32(); U32(); repeat(r,n,4); break;
    case 68: U32(); U32(); U32(); break;
    case 69: U32(); U32(); U32(); U32(); break;
    case 72: U32(); U32(); U32(); break;
    case 73: U32(); break;
    case 74: break;
    case 75: U32(); U32(); U32(); break;
    case 77: U32(); U32(); repeat(r,n,4); break;
    case 79: break;
    case 80: U32(); U32(); SK(3); break;
    case 81: U32(); U32(); U32(); break;
    default: r->error="unknown extra type (payload size cannot be inferred)"; return 0;
    }
#undef U8
#undef U16
#undef U32
#undef SK
#undef STR
    return 1;
}

static int world(Reader *r) {
    uint16_t version, name_len;
    uint32_t flags, width, height, tile_count;
    const uint8_t *name;
    if(!u16(r,&version) || !u32(r,&flags) || !u16(r,&name_len) || !take(r,name_len,&name) ||
       !u32(r,&width) || !u32(r,&height) || !u32(r,&tile_count)) {
        if(!r->error) r->error="truncated world header"; return 0;
    }
    if(version<0x19) { r->error="unsupported world version"; return 0; }
    if(!width || !height || tile_count>0xFE01u || (uint64_t)width*height<tile_count) {
        r->error="invalid world dimensions/tile count"; return 0;
    }
    if(!take(r,5,NULL)) return 0;
    printf("world version=%u flags=%u name=",version,flags);
    for(uint16_t i=0;i<name_len;i++) {
        unsigned char c=name[i]; if(c>=32 && c<127 && c!='\\' && c!='"') putchar(c);
        else printf("\\x%02x",c);
    }
    printf(" size=%ux%u tiles=%u\n",width,height,tile_count);
    for(uint32_t i=0;i<tile_count;i++) {
        uint16_t fg,bg,parent,tflags; uint8_t type=0;
        if(!u16(r,&fg)||!u16(r,&bg)||!u16(r,&parent)||!u16(r,&tflags)) return 0;
        if(tflags&2u) { uint16_t parent_data; if(!u16(r,&parent_data)) return 0; (void)parent_data; }
        size_t start=r->at;
        if(tflags&1u) {
            if(!u8(r,&type) || !extra(r,type,fg)) {
                fprintf(stderr,"tile %u (fg=%u) extra type=%u at byte %zu: %s\n",i,fg,type,start,r->error?r->error:"invalid extra data"); return 0;
            }
        }
        printf("tile index=%u x=%u y=%u fg=%u bg=%u parent=%u flags=0x%04x extra_type=%u extra_hex=",i,i%width,i/width,fg,bg,parent,tflags,type);
        for(size_t k=start;k<r->at;k++) printf("%02x",r->p[k]);
        putchar('\n');
        /* These foreground ids carry CBOR after the tile record in the
           supplied Go parser. XML items require items.dat metadata, which is
           intentionally not guessed here. */
        if(fg==15376 || fg==8642 || fg==15546) { uint32_t cb; if(!u32(r,&cb)||!take(r,cb,NULL)) return 0; }
    }
    if(!take(r,12,NULL)) return 0;
    uint32_t dropped,last_uid; uint16_t base_weather,unknown_weather,current_weather;
    if(!u32(r,&dropped)||!u32(r,&last_uid)) return 0;
    if(dropped>1000000u || (uint64_t)dropped*16u>r->n-r->at) { r->error="invalid dropped-item count"; return 0; }
    for(uint32_t i=0;i<dropped;i++) if(!take(r,16,NULL)) return 0;
    if(!u16(r,&base_weather)||!u16(r,&unknown_weather)||!u16(r,&current_weather)) return 0;
    printf("dropped_items=%u last_dropped_uid=%u weather=%u/%u\n",dropped,last_uid,base_weather,current_weather);
    if(r->at!=r->n) printf("trailing_bytes=%zu\n",r->n-r->at);
    return 1;
}

int main(int argc, char **argv) {
    if(argc!=2) { fprintf(stderr,"usage: %s world_payload.bin\n",argv[0]); return 2; }
    FILE *f=fopen(argv[1],"rb"); if(!f) { perror(argv[1]); return 2; }
    if(fseek(f,0,SEEK_END)!=0) { perror("fseek"); fclose(f); return 2; }
    long sz=ftell(f); if(sz<0 || fseek(f,0,SEEK_SET)!=0) { perror("ftell/fseek"); fclose(f); return 2; }
    uint8_t *buf=(uint8_t*)malloc((size_t)sz); if(!buf) { fprintf(stderr,"out of memory\n"); fclose(f); return 2; }
    if(fread(buf,1,(size_t)sz,f)!=(size_t)sz) { fprintf(stderr,"read failed\n"); free(buf); fclose(f); return 2; }
    fclose(f); Reader r={buf,(size_t)sz,0,NULL};
    int ok=world(&r); if(!ok) fprintf(stderr,"world decode failed at byte %zu: %s\n",r.at,r.error?r.error:"invalid packet");
    free(buf); return ok?0:1;
}
