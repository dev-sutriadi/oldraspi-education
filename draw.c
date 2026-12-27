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
static Button buttons[64];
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
    int x=320,y=195,w=120,h=72;
    int red=0xd91b32,blue=0x064596,green=0x008452;
    box(x-1,y-1,w+2,h+2,DARK);box(x,y,w,h,PAPER);
    switch(id){
    case 0:box(x,y,w,36,red);break;
    case 1:dot(x+60,y+36,22,red);break;
    case 2:case 3:box(x,y,40,h,id==2?blue:green);box(x+80,y,40,h,red);break;
    case 4:box(x,y,w,24,INK);box(x,y+24,w,24,red);box(x,y+48,w,24,GOLD);break;
    case 5:
        box(x,y,w,24,0xff9637);box(x,y+48,w,24,green);
        dot(380,231,11,NAVY);dot(380,231,10,PAPER);
        for(int i=0;i<24;i++)line(380,231,380+10*cos(i*3.141593/12),231+10*sin(i*3.141593/12),1,NAVY);
        break;
    case 6:case 11:box(x,y,w,24,red);box(x,y+48,w,24,id==6?blue:red);break;
    case 7:box(x,y,w,h,0x006a4e);dot(x+54,y+36,24,red);break;
    default:{
        int cross=id==8?GOLD:id==9?blue:PAPER;
        box(x,y,w,h,id==8?blue:id==9?PAPER:red);
        box(x+37,y,14,h,cross);box(x,y+29,w,14,cross);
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
    if(s->page==TASK)button(163,3,112,25,"Ulang (F5)",RESTART,0,0);
    if(s->page!=HELP)button(533,3,128,25,"Bantuan (F1)",SHOW_HELP,0,0);
    button(667,3,86,25,"Keluar",EXIT_APP,0,0);
    const char *hint="Panah  Pilih      Enter  Buka      Tab  Ganti filter      F1  Bantuan";
    if(s->page==HOME)home(s);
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
