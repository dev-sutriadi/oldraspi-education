#define _POSIX_C_SOURCE 200809L
#include <unistd.h>
#include "edu.h"
#include "modules/molecules.h"
#include "modules/atlas.h"
#include "modules/families.h"
#include <stdlib.h>
#include "ui.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>

enum { FACE=0xd4d0c8, LITE=0xeeeae2, PAPER=0xffffff, INK=0x151722,
       DARK=0x3e4145, DIM=0x817f77, NAVY=0x102d78, BLUE=0x2264af,
       GOLD=0xffcb43, GREEN=0x12603a, RED=0xb42129, SKY=0xb8ddff };
static cairo_t *c;
static Button buttons[ELEMENTS+FAMILIES+16];
static int count;
static void add(int x,int y,int w,int h,int what,int value){
    assert(count<(int)(sizeof buttons/sizeof *buttons));
    buttons[count++]=(Button){x,y,w,h,what,value};
}
Button hit(int x,int y){
    for(int i=count-1;i>=0;i--){
        Button b=buttons[i];
        if(x>=b.x&&x<b.x+b.w&&y>=b.y&&y<b.y+b.h)return b;
    }
    return (Button){0};
}
static void color(int col){
    cairo_set_source_rgb(c,(col>>16)/255.,((col>>8)&255)/255.,(col&255)/255.);
}
static void box(int x,int y,int w,int h,int col){
    color(col);cairo_rectangle(c,x,y,w,h);cairo_fill(c);
}
static void dot(int x,int y,int r,int col){
    color(col);cairo_arc(c,x,y,r,0,6.284);cairo_fill(c);
}
static void line(int x,int y,int a,int b,int width,int col){
    color(col);cairo_move_to(c,x,y);cairo_line_to(c,a,b);
    cairo_set_line_width(c,width);cairo_stroke(c);
}
static void frame(int x,int y,int w,int h,int down,int fill){
    int a=down?DIM:PAPER,b=down?DARK:LITE,d=down?LITE:DIM,e=down?PAPER:DARK;
    box(x,y,w,h,e);box(x,y,w-1,h-1,a);box(x+1,y+1,w-2,h-2,d);
    box(x+1,y+1,w-3,h-3,b);box(x+2,y+2,w-4,h-4,fill);
}
/* Anchor y at the vertical middle. Shrink only long labels. */
static void text(int x,int y,int max,int size,int bold,int col,const char *s){
    cairo_select_font_face(c,"DejaVu Sans",0,bold?CAIRO_FONT_WEIGHT_BOLD:CAIRO_FONT_WEIGHT_NORMAL);
    cairo_text_extents_t ext;
    cairo_set_font_size(c,size);cairo_text_extents(c,s,&ext);
    if(ext.x_advance>abs(max)){
        size=(int)(size*abs(max)/ext.x_advance);
        cairo_set_font_size(c,size);cairo_text_extents(c,s,&ext);
    }
    if(max<0)x-=(int)ext.x_advance/2;
    color(col);cairo_move_to(c,x,y+(size+1)/3);cairo_show_text(c,s);
}
static void button(int x,int y,int w,int h,const char *s,int what,int val,int active){
    frame(x,y,w,h,active,active?LITE:FACE);
    text(x+w/2,y+h/2,-(w-8),14,active,what?INK:DIM,s);
    if(what)add(x,y,w,h,what,val);
}
static void star(int x,int y,int r){
    cairo_new_path(c);
    for(int i=0;i<10;i++){
        double a=i*.62831853,rad=i%2?r*.48:r;
        cairo_line_to(c,x+rad*sin(a),y-rad*cos(a));
    }
    cairo_close_path(c);color(GOLD);cairo_fill_preserve(c);
    color(0x985909);cairo_set_line_width(c,1);cairo_stroke(c);
}
static void robot(int x,int y){
    box(x-1,y-14,2,6,INK);dot(x,y-14,3,RED);
    box(x-15,y-4,30,10,INK);box(x-12,y-10,24,22,INK);
    box(x-10,y-8,20,18,0x82c6dd);box(x-9,y-8,18,2,PAPER);
    box(x-8,y-5,16,9,0x183357);box(x-6,y-3,3,4,0x7affb7);
    box(x+3,y-3,3,4,0x7affb7);box(x-4,y+6,8,2,INK);
}
/* All icon geometry uses the same 40px coordinate system. */
static void icon(int id,int x,int y){
    cairo_save(c);cairo_translate(c,x,y);
    switch(id){
    case MATH:
        box(4,1,32,38,INK);frame(6,3,28,34,0,0x657590);
        box(9,6,22,10,INK);box(10,7,20,8,0xc2edba);
        text(14,11,16,9,1,INK,"123");
        for(int i=0;i<12;i++){
            int a=9+i%4*6,b=18+i/4*6;
            box(a,b,5,5,INK);box(a,b,4,4,i%4==3?0xff8852:PAPER);
        }break;
    case LANGUAGE:
        box(0,3,25,28,INK);box(1,4,23,26,BLUE);
        text(12,16,-19,20,1,PAPER,"A");
        box(16,12,24,27,INK);box(17,13,22,25,0xffd777);
        text(28,25,-19,20,1,0x8d2417,"B");break;
    case EARTH:
        box(18,30,4,8,DARK);box(9,37,22,2,INK);
        dot(20,17,18,INK);dot(20,17,17,0x2361bc);dot(18,15,14,0x4999e4);
        box(8,7,12,5,0x96cc62);box(6,11,9,7,0x96cc62);
        box(11,16,7,4,0x62ae46);box(15,19,9,6,0x96cc62);
        box(17,24,5,6,0x62ae46);box(25,8,7,6,0x84c64e);
        box(27,13,7,9,0x63ad49);box(14,3,10,2,PAPER);break;
    case SCIENCE:
        for(int i=0;i<32;i++){
            int w=i<11?6:i<29?6+(i-11)*2/3:17;
            box(20-w,i+6,w*2,1,INK);
            if(i<30)box(22-w,i+6,w*2-4,1,i<17?0xcceefa:0x18b69c);
        }
        box(11,4,18,5,INK);box(12,5,16,3,SKY);line(16,20,9,32,2,PAPER);
        dot(24,28,2,PAPER);dot(29,16,3,BLUE);dot(34,7,2,0x18b69c);break;
    case LOGIC:
        box(9,30,7,9,INK);box(24,30,7,9,INK);
        box(12,29,16,7,BLUE);robot(20,18);break;
    }
    cairo_restore(c);
}
static void banner(void){
    int y=31;
    box(6,y,748,84,NAVY);box(6,y+82,748,2,0x081540);
    for(int i=0;i<95;i++)box(374+i*4,y,4,82,0x102d78+(i/3)*0x010101);
    for(int i=0;i<28;i++){
        int u=403+(i*79)%335,v=39+(i*13)%51;
        box(u,v,2,2,SKY);if(i%5==0){box(u-2,v,6,1,PAPER);box(u,v-2,1,6,PAPER);}
    }
    /* Small campus skyline and a book with stepped pages. */
    dot(694,65,24,0xffdf78);
    for(int i=0;i<16;i++){
        box(463+i*8,111-i*2,166,2,0x347975);
        box(595+i*5,111-i*2,159-i*5,2,0x52975a);
    }
    for(int i=0;i<6;i++){
        int a=(int[]){516,546,565,680,707,733}[i],b=104-(i%3)*4;
        box(a-2,b-15,4,19,0x492e2c);
        for(int k=0;k<10;k++)box(a-k,b-31+k*2,2*k+2,2,0x133f43);
        for(int k=0;k<7;k++)box(a-k,b-31+k*2,k+1,2,0x78c463);
    }
    box(579,78,88,28,0xffe0a1);box(575,74,96,7,0xb34629);
    for(int i=0;i<8;i++)box(582+i*11,86,6,12,NAVY);
    box(605,70,36,36,0xfff6ce);box(615,87,16,19,0x69372b);
    box(622,88,2,18,GOLD);box(602,106,42,3,LITE);
    box(622,42,2,18,PAPER);box(624,42,15,5,0xff4d3d);box(624,47,15,5,PAPER);
    for(int k=0;k<10;k++)box(621-k*2,55+k*2,4+k*4,2,0xd55a34);
    dot(623,76,7,NAVY);dot(623,76,5,PAPER);box(623,72,1,5,INK);box(623,76,3,1,INK);
    box(21,55,64,42,0x071742);box(22,54,62,40,GOLD);
    for(int i=0;i<2;i++)for(int k=0;k<7;k++){
        int a=25+(i?13-k:k)*4,b=48+k;
        box(a,b,4,39,i?0xdcedff:PAPER);
        for(int j=0;j<4;j++)if(k&&k<6)box(a,b+9+j*6,4,2,0x83a7c6);
    }
    box(52,54,2,39,0x7092b5);box(65,50,6,21,0xdb3828);
    text(101,61,322,28,1,PAPER,"Ruztpi Education");
    text(103,92,329,14,0,0xd5e7ff,"Pilih aplikasi untuk mulai belajar.");
}
static void small_icon(int id,int a,int b){
    if(id==ALL){
        for(int i=0;i<4;i++)box(a-7+(i%2)*8,b-7+(i/2)*8,6,6,(int[]){0xf25333,0x58ab55,0x499bef,GOLD}[i]);
    }else if(id==STARRED)star(a,b,9);
    else if(id==RECENT){
        dot(a,b,8,BLUE);dot(a,b,6,PAPER);box(a-1,b-4,2,5,INK);box(a,b,4,2,INK);
    }else if(id==KNOWLEDGE){
        box(a-7,b-7,13,15,NAVY);box(a-6,b-7,11,14,0x379c73);
        box(a-4,b-7,1,14,GREEN);box(a-2,b-4,6,2,PAPER);
    }else{
        line(a-5,b+5,a+5,b-5,6,0x9c5221);line(a-5,b+4,a+4,b-5,4,GOLD);
        box(a+4,b-8,4,4,RED);box(a-8,b+6,3,3,INK);
    }
}
static void home(const State *s){
    banner();
    int ids[COUNT],n=visible(s,ids);
    frame(8,123,170,316,1,LITE);
    text(20,143,140,14,1,INK,"Koleksi");
    text(20,295,140,14,1,INK,"Kategori");
    for(int i=0;i<FILTERS;i++){
        int y=161+i*35+(i>=3?48:0),on=i==s->filter;
        if(on)box(13,y,160,31,NAVY);
        small_icon(i,29,y+15);
        text(46,y+15,124,14,0,on?PAPER:INK,filters[i]);
        add(13,y,160,31,FILTER,i);
    }
    box(19,274,146,1,DIM);box(19,275,146,1,PAPER);
    char buf[96];
    frame(185,123,567,316,1,PAPER);
    box(187,125,563,32,FACE);
    text(199,141,253,14,1,INK,"Daftar aplikasi");
    snprintf(buf,sizeof buf,"%d aplikasi",n);text(666,141,80,13,0,DARK,buf);
    box(187,157,563,1,DIM);box(468,166,1,264,0xe3e4e6);
    if(!n){
        text(468,279,-518,17,1,NAVY,s->filter==STARRED?"Belum ada favorit":"Belum ada riwayat");
        text(468,310,-518,14,0,DARK,s->filter==STARRED?"Pilih aplikasi di Semua aplikasi lalu tekan F.":"Buka satu aplikasi untuk memulai.");
    }
    for(int i=0;i<n;i++){
        int id=ids[i],x=194+(i%2)*281,y=165+(i/2)*91,on=id==s->selected;
        if(on){
            box(x,y,268,83,NAVY);
            for(int k=3;k<265;k+=3){box(x+k,y+3,1,1,PAPER);box(x+k,y+79,1,1,PAPER);}
            for(int k=3;k<79;k+=3){box(x+3,y+k,1,1,PAPER);box(x+264,y+k,1,1,PAPER);}
        }
        icon(id,x+12,y+22);text(x+65,y+29,162,17,1,on?PAPER:INK,catalog[id].name);
        text(x+65,y+54,196,13,0,on?0xd7eaff:DARK,catalog[id].description);
        snprintf(buf,sizeof buf,"%d",i+1);text(x+245,y+20,17,12,0,on?SKY:DIM,buf);
        if(s->history[id].favorite)star(x+222,y+19,9);
        add(x,y,268,83,SELECT,id);
    }
    if(n==5 && s->selected>=0){
        const Module *m=&catalog[s->selected];
        box(475,347,268,83,0xeff3f9);
        snprintf(buf,sizeof buf,"Nilai terbaik  •  %s",m->name);
        text(485,360,246,13,1,NAVY,buf);
        for(int t=0;t<3;t++){
            text(485,380+t*18,184,13,0,DARK,m->topics[t]);
            snprintf(buf,sizeof buf,"%u / 100",s->history[s->selected].best[t]);
            text(681,380+t*18,58,12,0,NAVY,buf);
        }
    }
    button(8,448,170,30,s->selected>=0&&s->history[s->selected].favorite?"Hapus favorit (F)":"Tambah favorit (F)",n?STAR:NONE,0,0);
    if(n){
        text(192,463,408,13,0,DARK,"Klik dua kali atau tekan Enter untuk membuka.");
        box(620,446,134,34,INK);
    }
    button(622,448,130,30,"Buka",n?OPEN:NONE,0,0);
}

static void flag(int id){
    /* Six flag designs adapted from Kalzium / OpenClipart, see NOTICE-Kalzium.txt. */
    int w=id==2||id==3?108:id==8?115:id==9?126:id==10?95:120;
    int x=380-w/2,y=195,h=72;
    int red=0xd91b32,blue=0x064596,green=0x008452;
    box(x-1,y-1,w+2,h+2,DARK);box(x,y,w,h,PAPER);
    switch(id){
    case 0:box(x,y,w,36,red);break;
    case 1:dot(x+60,y+36,22,red);break;
    case 2:case 3:box(x,y,36,h,id==2?0x00267f:0x008000);box(x+72,y,36,h,id==2?0xf31830:0xff0000);break;
    case 4:box(x,y,w,24,0);box(x,y+24,w,24,0xff0000);box(x,y+48,w,24,0xffe600);break;
    case 5:
        box(x,y,w,24,0xff9637);box(x,y+48,w,24,green);
        dot(380,231,11,NAVY);dot(380,231,10,PAPER);
        for(int i=0;i<24;i++)line(380,231,380+10*cos(i*3.141593/12),231+10*sin(i*3.141593/12),1,NAVY);
        break;
    case 6:case 11:box(x,y,w,24,red);box(x,y+48,w,24,id==6?blue:red);break;
    case 7:box(x,y,w,h,0x006a4e);dot(x+54,y+36,24,red);break;
    default:{
        int cross=id==8?0xffcc00:id==9?0x0062da:PAPER;
        int width=id==8?14:id==9?21:10;
        box(x,y,w,h,id==8?0x004073:id==9?PAPER:0xfb1b22);
        box(x+(id==8?36:id==9?35:31),y,width,h,cross);box(x,y+(h-width)/2,w,width,cross);
    }}
}
static void quiz(const Lesson *l){
    const Question *q=&l->q;
    int done=q->picked>=0;
    char buf[128];
    snprintf(buf,sizeof buf,"Soal %d / %d",l->round+1,ROUNDS);
    text(25,151,118,14,1,NAVY,buf);
    snprintf(buf,sizeof buf,"Benar %d",l->score);
    text(655,151,85,14,1,GREEN,buf);
    text(380,169,-490,17,0,INK,q->prompt);
    if(q->flag>=0)flag(q->flag);
    else text(380,228,-668,32,1,NAVY,q->title);
    for(int i=0;i<4;i++){
        int x=54+i%2*333,y=287+i/2*55,pick=i==q->picked;
        int bg=done&&q->correct==i?0xc1efd3:pick?0xffd2cb:LITE;
        frame(x,y,319,46,pick,bg);
        box(x+10,y+10,26,26,done&&i==q->correct?GREEN:pick?RED:NAVY);
        snprintf(buf,sizeof buf,"%d",i+1);
        text(x+23,y+23,-23,14,1,PAPER,buf);
        text(x+172,y+23,-248,17,0,INK,q->choice[i]);
        if(!done)add(x,y,319,46,ANSWER,i);
    }
    if(done){
        int yes=q->picked==q->correct;
        snprintf(buf,sizeof buf,yes?"Benar!  %s":"Jawaban yang tepat adalah %s.",q->choice[q->correct]);
        text(53,416,455,16,1,yes?GREEN:RED,buf);
        text(53,443,470,14,0,DARK,q->explain);
        button(534,408,172,41,l->round==ROUNDS-1?"Lihat hasil":"Berikutnya  →",NEXT,0,0);
    }else text(380,432,-570,14,0,DARK,"Klik jawaban atau tekan angka 1 sampai 4.");
}
static void logic(const Lesson *l){
    char buf[100];
    const char *dirs[]={"←","↑","→","↓"};
    for(int i=0;i<36;i++){
        int x=i%6,y=i/6,a=32+x*48,b=158+y*48;
        if(wall(l->topic,x,y))frame(a,b,48,48,0,0x576578);
        else box(a,b,47,47,(x+y)%2?0xe0ecfa:0xc8dbee);
        if(x==5&&!y)star(a+24,b+24,19);
        if(x==l->x&&y==l->y)robot(a+24,b+24);
    }
    text(349,161,385,16,1,NAVY,"Arahkan robot ke bintang");
    text(349,190,385,14,0,INK,"Susun arah, lalu jalankan dari titik awal.");
    snprintf(buf,sizeof buf,"Perintah  %d / %d",l->nsteps,MAX_STEPS);
    text(349,224,338,14,1,INK,buf);
    frame(348,242,374,68,1,LITE);
    for(int i=0;i<l->nsteps;i++)
        text(364+i%20*18,261+i/20*27,-18,17,1,i+1==l->blocked?RED:i<l->reached?GREEN:INK,dirs[l->steps[i]]);
    if(!l->complete){
        for(int i=0;i<4;i++)button(348+i*54,321,48,34,dirs[i],MOVE,i,0);
        button(569,321,153,34,"Hapus langkah",UNDO,0,0);
        button(569,405,153,39,"Jalankan",RUN,0,0);
        if(l->blocked){
            snprintf(buf,sizeof buf,"Langkah %d terhalang.",l->blocked);
            text(348,383,374,15,1,RED,buf);
        }else if(l->reached)text(348,383,374,15,1,NAVY,"Belum sampai. Tambahkan langkah.");
    }else{
        text(349,354,374,17,1,GREEN,"Berhasil mencapai bintang!");
        button(522,402,200,40,l->topic==2?"Kembali ke daftar":"Lintasan berikutnya",l->topic==2?BACK:TOPIC,l->topic+1,0);
    }
}
static void task(const State *s){
    const Lesson *l=&s->lesson;
    const Module *m=&catalog[l->app];
    char buf[100];
    box(8,33,744,60,NAVY);icon(l->app,23,43);
    text(82,62,301,23,1,PAPER,m->name);
    snprintf(buf,sizeof buf,"Nilai terbaik     %u / 100",s->history[l->app].best[l->topic]);
    text(519,62,218,15,1,PAPER,buf);
    frame(8,127,744,351,1,PAPER);
    for(int i=0;i<3;i++)button(8+249*i,97,246,30,m->topics[i],TOPIC,i,i==l->topic);
    if(s->page==SUMMARY){
        text(380,193,-677,22,1,NAVY,"Latihan selesai");
        snprintf(buf,sizeof buf,"%d / 100",l->score*100/ROUNDS);
        text(380,258,-620,43,1,GREEN,buf);
        snprintf(buf,sizeof buf,"%d jawaban benar dari %d soal",l->score,ROUNDS);
        text(380,313,-636,17,0,INK,buf);
        button(175,375,192,42,"Kembali ke daftar",BACK,0,0);
        button(390,375,192,42,"Latihan lagi",RESTART,0,0);
    }else if(l->app==LOGIC)logic(l);
    else quiz(l);
}
/* Draw just one illustration at a time. Editable SVGs never enter memory. */
static FILE *artwork(void){
    char path[4096];
    const char *root="/usr/share/ruztpi-education";
#ifdef EDU_TEST
    root=".";
#else
    char exe[4096];
    ssize_t n=readlink("/proc/self/exe",exe,sizeof exe-1);
    if(n>0&&n<(ssize_t)sizeof exe-1){
        exe[n]=0;
        char *slash=strrchr(exe,'/');
        if(slash){
            *slash=0;
            if(strcmp(exe,"/usr/bin"))root=exe;
        }
    }
#endif
    if(snprintf(path,sizeof path,"%s/assets/kalzium/school.rgb565",root)>=(int)sizeof path)return 0;
    return fopen(path,"rb");
}
static int illustration(FILE *f,int x,int y){
    cairo_surface_t *img=cairo_image_surface_create(CAIRO_FORMAT_RGB16_565,96,96);
    cairo_surface_flush(img);
    unsigned char *data=cairo_image_surface_get_data(img);
    int ok=data&&cairo_image_surface_get_stride(img)==192&&
        fread(data,192,96,f)==96&&data[0]+data[1]!=0; /* Black key for omitted cards. */
    if(ok){
        const unsigned short one=1;
        if(!*(const unsigned char *)&one)for(int i=0;i<96*192;i+=2){
            unsigned char b=data[i];data[i]=data[i+1];data[i+1]=b;
        }
        cairo_surface_mark_dirty(img);
        cairo_save(c);
        cairo_set_source_surface(c,img,x-48,y);
        cairo_rectangle(c,x-48,y,96,96);cairo_fill(c);
        cairo_restore(c);
    }
    cairo_surface_destroy(img);
    return ok;
}
static void molecule(int x,int y,const Diagram *d){
    for(int j=1;j<d->n;j++){
        ModelAtom a=d->atom[j];
        int dy=a.order==2?3:0; /* CO2 has horizontal double bonds. */
        line(x,y-dy,x+a.x,y+a.y-dy,3,DARK);
        if(dy)line(x,y+dy,x+a.x,y+a.y+dy,3,DARK);
    }
    for(int j=0;j<d->n;j++){
        ModelAtom a=d->atom[j];
        char label[]={a.symbol,0};
        int fg=a.symbol=='H'?INK:PAPER,bg=a.symbol=='H'?SKY:a.symbol=='O'?RED:DARK;
        dot(x+a.x,y+a.y,16,INK);dot(x+a.x,y+a.y,15,bg);
        text(x+a.x,y+a.y,-26,16,1,fg,label);
    }
}
/* Original vector drawings for the seven SVGs not redistributed here. */
static int own_card(int n,int x,int y,const char *symbol){
    int a=x-48;
    switch(n){
    case 2: /* Helium balloon */
        line(x,y+50,x+8,y+61,1,DARK);line(x+8,y+61,x+3,y+71,1,DARK);
        dot(x,y+29,25,NAVY);dot(x,y+29,23,BLUE);
        dot(x-8,y+18,6,SKY);dot(x-8,y+17,4,PAPER);box(x-3,y+52,7,6,NAVY);
        break;
    case 3: /* Lithium-ion phone battery */
        frame(x-20,y+3,40,66,0,DARK);box(x-15,y+11,30,47,PAPER);
        box(x-5,y+6,10,2,FACE);dot(x,y+63,3,FACE);
        box(x-5,y+18,10,4,INK);box(x-10,y+21,20,29,INK);
        box(x-8,y+23,16,25,PAPER);
        for(int i=0;i<3;i++)box(x-7,y+29+6*i,14,5,GREEN);
        break;
    case 9: /* Fluoride toothpaste */
        box(a+7,y+44,82,7,BLUE);box(a+7,y+42,48,4,SKY);
        for(int i=0;i<9;i++)box(a+57+3*i,y+31,2,13,0x109696);
        line(a+57,y+28,a+79,y+28,6,NAVY);dot(a+80,y+27,4,NAVY);
        line(a+57,y+27,a+79,y+27,3,SKY);line(a+79,y+27,a+84,y+22,3,SKY);
        break;
    case 54: /* Xenon camera flash */
        frame(x-32,y+26,64,39,0,DARK);box(x-18,y+5,36,21,INK);
        box(x-15,y+8,30,12,SKY);box(x-13,y+10,26,8,PAPER);
        dot(x,y+45,16,FACE);dot(x,y+45,13,INK);dot(x,y+45,9,NAVY);
        dot(x-3,y+42,3,SKY);box(x+20,y+31,7,4,RED);
        break;
    case 60: /* Neodymium disc magnets */
        for(int i=0;i<3;i++){
            int p=x-7+7*i,q=y+45-i*13;
            box(p-23,q,46,10,DARK);box(p-19,q,7,10,FACE);
            cairo_save(c);cairo_translate(c,p,q);cairo_scale(c,1,.38);
            dot(0,0,23,DARK);dot(0,0,21,FACE);dot(-3,-2,14,LITE);
            cairo_restore(c);
        }
        break;
    case 74: /* Tungsten filament */
        dot(x,y+26,23,DARK);dot(x,y+26,21,0xffeb99);
        box(x-10,y+42,20,11,0xffeb99);
        for(int i=-1;i<=1;i+=2)line(x+i*5,y+52,x+i*10,y+26,2,DARK);
        for(int i=0;i<4;i++)line(x-10+5*i,y+26+i%2*6,x-5+5*i,y+32-i%2*6,2,RED);
        box(x-10,y+53,20,13,DARK);
        for(int i=0;i<3;i++)box(x-10,y+54+4*i,20,2,FACE);
        break;
    case 83: /* Stepped bismuth crystal */
        cairo_save(c);cairo_translate(c,x,y+34);cairo_scale(c,1,.75);cairo_rotate(c,.55);
        for(int i=0;i<7;i++){
            int r=32-i*4;
            int palette[]={NAVY,BLUE,0x079b98,GOLD,RED,0x873d99,NAVY};
            box(-r,-r,2*r,2*r,palette[i]);
            line(-r,-r,r,-r,1,SKY);line(-r,-r,-r,r,1,LITE);
        }
        cairo_restore(c);
        break;
    default:return 0;
    }
    box(a,y+72,96,24,0x959b95);
    text(x,y+84,-80,26,0,PAPER,symbol);
    return 1;
}
static const int palette[]={
    0xffb5a7,0xffda9b,0xffef9f,0xb9d9f6,0x8ddac9,
    0xbdea9f,0x9ee7f5,0xd3c2ff,0xf6bdde,0xdecbb6
};
static const char *const family_name[]={
    "Logam alkali","Alkali tanah","Logam transisi","Pascatransisi","Metaloid",
    "Nonlogam","Halogen","Gas mulia","Lantanida","Aktinida"
};
static void periodic(const State *s){
    char label[64];
    frame(8,34,744,444,1,PAPER);
    box(10,36,740,37,NAVY);
    text(24,54,274,19,1,PAPER,"Tabel periodik unsur");
    int current=s->element;
    snprintf(label,sizeof label,"%d   •   %s   %s",current,atlas[current-1][0],atlas[current-1][1]);
    text(352,54,223,15,1,PAPER,label);
    button(582,41,159,27,"Detail (Enter)",SHOW_DETAIL,current,0);
    for(int i=1;i<=18;i++){
        snprintf(label,sizeof label,"%d",i);
        text(50+(i-1)*39,86,-33,12,1,DARK,label);
    }
    for(int i=1;i<=7;i++){
        snprintf(label,sizeof label,"%d",i);
        text(20,116+(i-1)*39,-17,12,1,DARK,label);
    }
    /* Legend in the space above the transition metals. */
    for(int i=0;i<FAMILIES;i++){
        int x=120+(i/5)*190,y=107+(i%5)*22;
        frame(x-5,y-10,180,21,0,LITE);
        add(x-5,y-10,180,21,SHOW_FAMILY,i);
        text(x+160,y,-18,14,1,NAVY,"›");
        box(x,y-7,16,15,DARK);box(x+1,y-6,14,13,palette[i]);
        text(x+24,y,131,13,0,INK,family_name[i]);
    }
    for(int i=0;i<2;i++){
        int y=97+(5+i)*39;
        box(109,y,38,38,palette[8+i]);
        text(128,y+19,-36,11,1,NAVY,i?"89–103":"57–71");
        text(60,405+i*39,-92,13,1,DARK,family_name[8+i]);
    }
    for(int z=1;z<=ELEMENTS;z++){
        const Element *e=&chemistry[z];
        int x=31+(e->col-1)*39,y=97+(e->row-1)*39+(e->row>7?16:0);
        box(x,y,38,38,z==current?NAVY:DIM);
        int d=z==current?3:1;
        box(x+d,y+d,38-2*d,38-2*d,palette[e->family]);
        snprintf(label,sizeof label,"%d",z);
        text(x+19,y+10,-32,11,0,DARK,label);
        text(x+19,y+25,-32,16,1,INK,atlas[z-1][0]);
        add(x,y,38,38,SHOW_DETAIL,z);
    }
}
static int outer_shell(const Element *e){
    for(int i=6;i>0;i--)if(e->shell[i])return i;
    return 0;
}
static void atom_diagram(const Element *e,int x,int y,const char *symbol,int highlight){
    /* Schematic rings, not distances or electron trajectories. */
    for(int i=0;i<7;i++){
        int n=e->shell[i],r=24+i*10;
        if(!n)continue;
        cairo_new_path(c);color(0x7893b1);cairo_set_line_width(c,1);
        cairo_arc(c,x,y,r,0,6.284);cairo_stroke(c);
        for(int j=0;j<n;j++){
            double a=6.28318530718*j/n+i*.43;
            dot(x+lround(r*cos(a)),y+lround(r*sin(a)),i==highlight?4:3,i==highlight?RED:BLUE);
        }
    }
    dot(x,y,16,NAVY);
    text(x,y,-27,15,1,PAPER,symbol);
}
static void shell_counts(const Element *e,char *buf,size_t size){
    buf[0]=0;
    for(int i=0;i<7;i++)if(e->shell[i]){
        size_t used=strlen(buf);
        snprintf(buf+used,size-used,"%s%d",used?"  ·  ":"",e->shell[i]);
    }
}
static void family_view(const State *s){
    int z=s->member,kind=chemistry[z].family;
    const Element *e=&chemistry[z];
    char label[160],shells[48];
    frame(8,34,744,444,1,PAPER);
    box(10,36,740,41,NAVY);
    box(26,46,21,21,palette[kind]);
    text(59,56,302,21,1,PAPER,family_name[kind]);
    button(396,42,170,29,"← Jenis sebelumnya",SHOW_FAMILY,(kind+FAMILIES-1)%FAMILIES,0);
    button(572,42,165,29,"Jenis berikutnya →",SHOW_FAMILY,(kind+1)%FAMILIES,0);
    for(int i=0;i<3;i++)
        text(27,97+23*i,704,15,i==0,i==0?NAVY:INK,family_intro[kind][i]);
    box(25,163,710,1,FACE);
    int n=0;
    for(int k=1;k<=ELEMENTS;k++){
        if(chemistry[k].family!=kind)continue;
        int x=26+(n%10)*71,y=193+(n/10)*33;
        frame(x,y,67,30,k==z,k==z?NAVY:palette[kind]);
        text(x+33,y+15,-57,16,1,k==z?PAPER:INK,atlas[k-1][0]);
        add(x,y,67,30,PICK_MEMBER,k);
        n++;
    }
    snprintf(label,sizeof label,"%d anggota   •   Pilih lambang unsur untuk membandingkan",n);
    text(27,178,690,14,1,DARK,label);
    int y=201+((n+9)/10)*33,h=466-y;
    frame(24,y,712,h,1,0xeaf1fa);
    int left=h>170?214:159;
    int center=(24+left)/2;
    int outer=outer_shell(e);
    double scale=(h>170?81.:55.)/(28.+10.*outer);
    if(scale>1.45)scale=1.45;
    cairo_save(c);
    cairo_translate(c,center,y+h/2);cairo_scale(c,scale,scale);
    atom_diagram(e,0,0,atlas[z-1][0],outer);
    cairo_restore(c);
    int gap=(h-46)/4;
    snprintf(label,sizeof label,"%s  (%s)   •   %d",atlas[z-1][1],atlas[z-1][0],z);
    text(left,y+24,552-left,19,1,NAVY,label);
    button(562,y+10,161,29,"Lihat detail (Enter)",SHOW_DETAIL,z,0);
    if(e->row<=7)
        snprintf(label,sizeof label,"Golongan %d    •    Periode %d",e->col,e->row);
    else
        snprintf(label,sizeof label,"Deret %s    •    Periode %d",family_name[kind],e->row-2);
    text(left,y+24+gap,263,14,0,DARK,label);
    snprintf(label,sizeof label,"%d elektron terluar",e->shell[outer]);
    int marker=h>170?509:393;
    dot(marker,y+24+gap,5,RED);
    text(marker+13,y+24+gap,176,14,1,RED,label);
    shell_counts(e,shells,sizeof shells);
    snprintf(label,sizeof label,"Elektron per kulit     %s",shells);
    text(left,y+24+gap*2,510,15,1,NAVY,label);
    snprintf(label,sizeof label,"%s     %s",z>=103?"Konfigurasi (teori)":"Konfigurasi",e->configuration);
    text(left,y+24+gap*3,510,14,0,INK,label);
    if(kind==ALKALI||kind==ALKALINE){
        const char *sym=atlas[z-1][0];
        snprintf(label,sizeof label,"%s melepas %s elektron menjadi %s%s dengan %d elektron.",
            sym,kind==ALKALI?"satu":"dua",sym,kind==ALKALI?"⁺":"²⁺",z-e->shell[outer]);
        text(left,y+24+gap*4,720-left,14,0,INK,label);
    }else text(left,y+24+gap*4,720-left,14,0,INK,member_reason(z));
}
static void detail(const State *s){
    int from_family=s->page==MEMBER_DETAIL;
    int z=from_family?s->member:s->element;
    const Element *e=&chemistry[z];
    const char *symbol=atlas[z-1][0];
    char label[128],position[80],shells[48]="",temperatures[80],particles[80];
    frame(8,34,744,444,1,PAPER);
    box(10,36,740,43,NAVY);
    snprintf(label,sizeof label,"%s  (%s)",atlas[z-1][1],symbol);
    text(29,57,355,22,1,PAPER,label);
    if(from_family){
        button(436,43,148,29,"← Sejenis",MEMBER_STEP,-1,0);
        button(591,43,147,29,"Sejenis →",MEMBER_STEP,1,0);
    }else{
        button(436,43,148,29,"← Sebelumnya",z>1?SHOW_DETAIL:NONE,z-1,0);
        button(591,43,147,29,"Berikutnya →",z<ELEMENTS?SHOW_DETAIL:NONE,z+1,0);
    }

    frame(24,97,166,166,1,PAPER);
    FILE *f=artwork();
    cairo_save(c);cairo_translate(c,35,108);cairo_scale(c,1.5,1.5);
    int ok=f&&!fseek(f,(z-1)*18432L,SEEK_SET)&&illustration(f,48,0);
    if(f)fclose(f);
    if(!ok&&!own_card(z,48,0,symbol)){
        box(0,0,96,96,palette[e->family]);text(48,48,-86,38,1,NAVY,symbol);
    }
    cairo_restore(c);
    frame(25,275,164,31,0,palette[e->family]);
    text(99,290,-133,15,1,INK,family_name[e->family]);
    text(175,290,-18,15,1,NAVY,"?");
    add(25,275,164,31,from_family?BACK:SHOW_FAMILY,e->family);
    text(107,327,-161,13,0,DARK,"Nomor atom");
    snprintf(label,sizeof label,"%d",z);
    text(107,358,-150,33,1,NAVY,label);

    if(e->row<8)snprintf(position,sizeof position,"Golongan %d   •   Periode %d",e->col,e->row);
    else snprintf(position,sizeof position,"%s   •   Periode %d",family_name[e->family],e->row-2);
    snprintf(particles,sizeof particles,"%d proton   •   %d elektron",z,z);
    shell_counts(e,shells,sizeof shells);
    snprintf(temperatures,sizeof temperatures,"%s    /    %s",e->melt,e->boil);
    const char *rows[][2]={
        {"Letak",position},{"Atom netral",particles},{"Bobot atom standar",e->weight},
        {"Leleh / didih (K)",temperatures},{"Dikenal sejak",e->year},
        {z>=103?"Konfigurasi (teori)":"Konfigurasi elektron",e->configuration},
        {"Elektron per kulit",shells}
    };
    for(int i=0;i<7;i++){
        int y=114+39*i;
        if(!(i%2))box(203,y-18,344,37,0xeaf1fa);
        text(212,y-8,326,12,1,NAVY,rows[i][0]);text(212,y+8,326,14,0,INK,rows[i][1]);
    }
    text(646,115,-177,14,1,NAVY,"Kulit elektron");
    atom_diagram(e,646,226,symbol,-1);
    text(646,335,-175,12,0,DARK,"Skema tanpa skala");
    box(24,386,712,59,0xf8f3da);
    text(36,400,680,13,1,NAVY,"Tahukah kamu?");
    text(36,423,688,15,0,INK,notes[z]);
    text(28,461,700,12,0,DARK,"—  Nilai tidak tersedia atau tidak berlaku.      Data dari CIAAW, PubChem dan NIST.");
}
static void gallery(const State *s){
    int page=s->gallery;
    char caption[96];
    frame(8,34,744,444,1,PAPER);
    box(10,36,740,38,NAVY);
    text(26,55,320,18,1,PAPER,"Sains   /   Galeri kimia");
    button(428,42,153,26,"Unsur (1)",GOTO_PAGE,0,page<ATLAS_PAGES);
    button(585,42,153,26,"Molekul (2)",GOTO_PAGE,ATLAS_PAGES,page==ATLAS_PAGES);
    if(page==ATLAS_PAGES){
        static const char *labels[]={"Air  •  H₂O","Karbon dioksida  •  CO₂","Metana  •  CH₄"};
        static const char *info[]={"2 hidrogen dan 1 oksigen","1 karbon dan 2 oksigen","1 karbon dan 4 hidrogen"};
        text(380,125,-685,20,1,NAVY,"Ikatan dalam molekul");
        text(380,156,-680,14,0,DARK,"Setiap lingkaran mewakili satu atom. Dua garis menunjukkan ikatan rangkap dua.");
        for(int i=0;i<3;i++){
            int x=140+i*240;
            if(i)box(x-120,188,1,199,FACE);
            molecule(x,i?261:239,&diagrams[i]);
            text(x,356,-220,16,1,NAVY,labels[i]);
            text(x,385,-224,14,0,INK,info[i]);
        }
        text(380,445,-694,14,0,DARK,"Diagram dua dimensi ini menyederhanakan bentuk ruang molekul.");
        return;
    }
    FILE *f=artwork();
    if(f&&fseek(f,(long)page*PER_PAGE*192*96,SEEK_SET)){fclose(f);f=NULL;}
    for(int i=0;i<PER_PAGE;i++){
        int k=page*PER_PAGE+i;
        if(k>=ELEMENTS)break;
        int x=80+120*(i%6),y=85+165*(i/6);
        frame(x-58,y,116,160,1,PAPER);
        add(x-58,y,116,160,SHOW_DETAIL,k+1);
        if((!f||!illustration(f,x,y+7))&&!own_card(k+1,x,y+7,atlas[k][0])){
            box(x-48,y+7,96,96,0xeaf1fa);
            text(x,y+55,-91,35,1,NAVY,atlas[k][0]);
        }
        snprintf(caption,sizeof caption,"%d  •  %s",k+1,atlas[k][0]);
        text(x,y+119,-108,15,1,NAVY,caption);
        text(x,y+141,-108,14,0,INK,atlas[k][1]);
    }
    if(f)fclose(f);
    int first=page*PER_PAGE+1,end=first+PER_PAGE-1;
    snprintf(caption,sizeof caption,"Nomor atom %d–%d     •     Halaman %d / %d",first,end>ELEMENTS?ELEMENTS:end,page+1,ATLAS_PAGES);
    text(380,445,-375,15,1,NAVY,caption);
    button(23,427,157,34,"←  Sebelumnya",page?GOTO_PAGE:NONE,page-1,0);
    button(580,427,157,34,"Berikutnya  →",page+1<ATLAS_PAGES?GOTO_PAGE:NONE,page+1,0);
}
static void credits(void){
    frame(8,34,744,444,1,PAPER);
    box(10,36,740,56,NAVY);
    text(30,63,540,22,1,PAPER,"Kredit Ruztpi Education");
    text(654,63,80,15,1,PAPER,"v" VERSION);
    text(31,121,690,18,1,NAVY,"Kalzium  •  KDE Education");
    text(31,146,690,14,0,DARK,"invent.kde.org/education/kalzium    •    7 ilustrasi tambahan oleh Ruztpi Education");
    const char *rows[][3]={
        {"111 ilustrasi unsur","Jarle Akselsen","GPL-2.0-only"},
        {"Data molekul","Jerome Pansanel (2006)","BSD-3-Clause"},
        {"Enam bendera","OpenClipart","CC0-1.0"}
    };
    for(int i=0;i<3;i++){
        int y=187+i*36;
        if(i!=1)box(29,y-18,700,36,0xeaf1fa);
        text(41,y,185,14,1,NAVY,rows[i][0]);
        text(246,y,280,14,0,INK,rows[i][1]);
        text(576,y,140,14,1,DARK,rows[i][2]);
    }
    text(31,306,692,16,1,NAVY,"Acuan fitur dari KDE Education");
    text(31,332,694,14,0,INK,"KBruch, KAlgebra, KWordQuiz, Parley, Kanagram, KHangMan, KGeography,");
    text(31,353,694,14,0,INK,"Marble, Kalzium, KStars, Step dan KTurtle. Data unsur dari CIAAW, PubChem dan NIST.");
    box(29,378,700,1,FACE);
    text(31,400,696,14,1,NAVY,"Sumber gambar dan lisensi");
    text(31,425,698,13,0,DARK,"SVG asli ada di assets/kalzium. Lihat NOTICE-Kalzium.txt dan GPL-2.0.txt di folder docs");
    text(31,446,698,13,0,DARK,"atau di /usr/share/licenses/ruztpi-education jika dipasang lewat apk.");
}
static void help(void){
    frame(8,34,744,444,1,PAPER);
    text(36,72,680,24,1,NAVY,"Panduan Ruztpi Education");
    const char *rows[][2]={
        {"Daftar aplikasi","Panah memilih aplikasi. Enter atau klik dua kali untuk membuka."},
        {"Pintasan","Angka 1–5 membuka aplikasi sesuai nomor yang tampil."},
        {"Koleksi","Tab mengganti filter. F menambah atau menghapus favorit."},
        {"Latihan","Tab mengganti topik. F5 mengulang latihan dari awal."},
        {"Kuis","Tekan 1–4 untuk menjawab dan Enter untuk melanjutkan."},
        {"Logika","Panah menyusun langkah. Backspace menghapus. Enter menjalankan."},
        {"Navigasi","Esc untuk kembali. Ctrl+Q untuk keluar dari aplikasi."},
        {"Sains","T membuka tabel, M galeri. Klik legenda atau tekan J untuk jenis unsur."},
        {"Nilai","Skor terbaik per topik dan favorit disimpan di komputer ini."}
    };
    for(int i=0;i<(int)(sizeof rows/sizeof *rows);i++){
        if(!(i%2))box(30,108+38*i,700,37,0xeaf1fa);
        text(41,126+i*38,141,14,1,NAVY,rows[i][0]);text(191,126+i*38,529,14,0,INK,rows[i][1]);
    }
}
void paint(const State *s,cairo_surface_t *surface){
    c=cairo_create(surface);count=0;
    cairo_set_antialias(c,CAIRO_ANTIALIAS_NONE);
    box(0,0,WIDTH,HEIGHT,FACE);
    if(s->page==HOME){
        small_icon(ALL,19,16);
        text(37,16,279,14,1,INK,"Pusat Belajar");
    }else button(7,3,147,25,"←  Kembali (Esc)",BACK,0,0);
    int chem=s->page==TASK&&s->lesson.app==SCIENCE&&s->lesson.topic==0;
    if(chem||s->page==GALLERY)
        button(160,3,143,25,"Tabel periodik (T)",SHOW_TABLE,0,0);
    if(chem||s->page==PERIODIC)
        button(308,3,96,25,"Galeri (M)",SHOW_GALLERY,0,0);
    if(s->page==TASK&&!chem)button(163,3,112,25,"Ulang (F5)",RESTART,0,0);
    if(s->page!=CREDITS)button(410,3,117,25,"Kredit (F2)",SHOW_CREDITS,0,0);
    if(s->page!=HELP)button(533,3,128,25,"Bantuan (F1)",SHOW_HELP,0,0);
    button(667,3,86,25,"Keluar",EXIT_APP,0,0);
    const char *hint="Panah  Pilih      Enter  Buka      Tab  Ganti filter      F1  Bantuan";
    if(s->page==HOME)home(s);
    else if(s->page==GALLERY){gallery(s);hint="Klik kartu untuk detail    1  Unsur    2  Molekul    ← →  Halaman    Esc  Kuis";}
    else if(s->page==PERIODIC){periodic(s);hint="Klik unsur atau jenis pada legenda.     J  Jenis unsur     Enter  Detail";}
    else if(s->page==FAMILY){family_view(s);hint="← →  Pilih unsur     ↑ ↓  Ganti jenis     Enter  Detail     Esc  Kembali";}
    else if(s->page==DETAIL||s->page==MEMBER_DETAIL){
        detail(s);hint="← →  Ganti unsur     J  Jenis unsur     Esc  Kembali     F2  Kredit";
    }
    else if(s->page==CREDITS){credits();hint="Esc  Kembali ke tampilan sebelumnya";}
    else if(s->page==HELP){help();hint="Esc  Kembali ke tampilan sebelumnya";}
    else{
        task(s);
        hint=s->lesson.app==LOGIC?"Panah  Arah     Backspace  Hapus     Enter  Jalankan     Tab  Ganti lintasan":
            "Tab  Ganti topik       F5  Ulangi       Esc  Kembali ke daftar";
        if(s->lesson.complete)hint="Enter  Ulangi       Tab  Topik berikutnya       Esc  Kembali ke daftar";
    }
    frame(6,486,619,21,1,FACE);frame(628,486,126,21,1,FACE);
    text(13,496,606,13,0,INK,hint);text(691,496,-116,12,0,DARK,s->persist?"Luring   v" VERSION:"Tanpa simpan");
    cairo_destroy(c);c=NULL;
}
