#define _POSIX_C_SOURCE 200809L
#include "ui.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <X11/keysym.h>

static State s;
static cairo_surface_t *canvas;
static void render(void){
    paint(&s,canvas);
    assert(cairo_surface_status(canvas)==CAIRO_STATUS_SUCCESS);
}
static void click(int x,int y,int what){
    Button b=hit(x,y);
    assert(b.what==what);
    action(&s,b.what,b.value);
    render();
}
static void menu(void){
    int ids[COUNT];
    char dir[]="/tmp/ruztpi-XXXXXX";
    assert(mkdtemp(dir));
    init_state(&s,dir);
    assert(visible(&s,ids)==COUNT);
    render();
    click(34,209, FILTER);
    assert(s.selected==-1 && !hit(690,459).what);
    click(35,179,FILTER);
    click(518,215,SELECT);
    assert(s.selected==LANGUAGE);
    click(88,460,STAR);
    click(695,465,OPEN);
    assert(s.page==TASK&&s.lesson.app==LANGUAGE);
    click(610,14,SHOW_HELP);
    assert(s.page==HELP);
    click(65,12,BACK);
    assert(s.page==TASK);
    click(63,12,BACK);
    key(&s,XK_Down,0);
    key(&s,XK_Return,0);
    assert(s.lesson.app==SCIENCE);
    key(&s,XK_Escape,0);
    action(&s,FILTER,RECENT);
    assert(visible(&s,ids)==2&&ids[0]==SCIENCE&&ids[1]==LANGUAGE);
    action(&s,FILTER,KNOWLEDGE);assert(visible(&s,ids)==4);
    action(&s,FILTER,SKILLS);assert(visible(&s,ids)==1);
    s.history[SCIENCE].best[2]=70;
    save_state(&s);
    assert(!s.dirty);
    init_state(&s,dir);
    assert(s.history[SCIENCE].best[2]==70);
    action(&s,FILTER,STARRED);
    assert(visible(&s,ids)==1&&s.selected==LANGUAGE);
    key(&s,'f',0);assert(s.selected==-1);
    assert(!unlink(s.path));assert(!rmdir(dir));
}
static void gallery(void){
    init_state(&s,NULL);
    key(&s,'4',0);render();
    Lesson before;
    memcpy(&before,&s.lesson,sizeof before);
    click(321,16,SHOW_GALLERY);
    assert(s.page==GALLERY&&s.gallery==0);
    assert(!cairo_surface_write_to_png(canvas,"tests/galeri.png"));
    click(629,444,GOTO_PAGE);
    assert(s.gallery==1);
    key(&s,XK_Left,0);
    for(int i=0;i<ATLAS_PAGES;i++){
        render();assert(s.gallery==i);
        key(&s,XK_Right,0);
    }
    assert(s.gallery==ATLAS_PAGES-1);
    click(659,52,GOTO_PAGE);
    assert(s.gallery==ATLAS_PAGES);
    assert(!cairo_surface_write_to_png(canvas,"tests/molekul.png"));
    click(442,15,SHOW_CREDITS);
    assert(s.page==CREDITS);
    assert(!cairo_surface_write_to_png(canvas,"tests/kredit.png"));
    key(&s,XK_F1,0);assert(s.page==HELP);
    key(&s,XK_F2,0);key(&s,XK_Escape,0);
    assert(s.page==GALLERY&&s.gallery==ATLAS_PAGES);
    key(&s,'1',0);assert(!s.gallery);
    key(&s,XK_Escape,0);assert(s.page==TASK);
    assert(!memcmp(&before,&s.lesson,sizeof before));
    key(&s,XK_Tab,0);key(&s,'m',0);assert(s.page==TASK);
}
static void periodic(void){
    init_state(&s,NULL);s.persist=1;
    key(&s,'4',0);key(&s,'1',0);render();
    Lesson before;
    memcpy(&before,&s.lesson,sizeof before);
    click(226,15,SHOW_TABLE);
    assert(s.page==PERIODIC);
    assert(!cairo_surface_write_to_png(canvas,"tests/tabel.png"));
    assert(hit(323,233).value==26&&hit(323,233).what==SHOW_DETAIL);
    assert(hit(714,111).value==2&&hit(714,350).value==118);
    assert(hit(127,403).value==57&&hit(674,443).value==103);
    assert(!hit(303,169).what);
    for(int z=1;z<=ELEMENTS;z++){
        const Element *e=&chemistry[z];
        assert(e->row>=1&&e->row<=9&&e->col>=1&&e->col<=18&&e->family<10);
        assert(notes[z]&&notes[z][0]&&e->weight[0]&&e->configuration[0]);
        int electrons=0;
        for(int i=0;i<7;i++)electrons+=e->shell[i];
        assert(electrons==z);
        int x=50+39*(e->col-1),y=116+39*(e->row-1)+(e->row>7?16:0);
        click(x,y,SHOW_DETAIL);
        assert(s.page==DETAIL&&s.element==z);
        if(z==26){
            assert(!strcmp(e->weight,"55,845"));
            assert(!cairo_surface_write_to_png(canvas,"tests/besi.png"));
            key(&s,XK_F2,0);key(&s,XK_Escape,0);
            assert(s.page==DETAIL&&s.element==26);
        }
        if(z==1||z==ELEMENTS){
            key(&s,z==1?XK_Left:XK_Right,0);
            assert(s.element==z);
        }
        key(&s,XK_Escape,0);render();assert(s.page==PERIODIC);
    }
    key(&s,XK_Up,0);assert(s.element==86);
    key(&s,XK_Down,0);key(&s,XK_Return,0);render();
    assert(s.page==DETAIL&&s.element==118);
    click(492,58,SHOW_DETAIL);assert(s.element==117);
    click(673,59,SHOW_DETAIL);assert(s.element==118);
    click(43,14,BACK);click(346,14,SHOW_GALLERY);
    assert(s.gallery==9&&s.page==GALLERY);
    click(440,320,SHOW_DETAIL);
    assert(s.page==DETAIL&&s.element==118);
    key(&s,XK_Escape,0);assert(s.page==GALLERY&&s.gallery==9);
    key(&s,'t',0);assert(s.page==PERIODIC);
    key(&s,XK_Escape,0);assert(s.page==TASK);
    assert(!memcmp(&before,&s.lesson,sizeof before));
    key(&s,XK_Tab,0);key(&s,'t',0);assert(s.page==TASK);
}
static void families(void){
    static const int expected[FAMILIES]={6,6,38,11,7,7,6,7,15,15};
    int seen[ELEMENTS+1]={0};
    init_state(&s,NULL);s.persist=1;
    key(&s,'4',0);key(&s,'1',0);key(&s,'t',0);render();
    Lesson before;
    memcpy(&before,&s.lesson,sizeof before);
    for(int f=0;f<FAMILIES;f++){
        int x=120+190*(f/5),y=107+22*(f%5);
        assert(hit(x+7,y).what==SHOW_FAMILY&&hit(x+7,y).value==f);
        click(x+45,y,SHOW_FAMILY);
        assert(s.page==FAMILY&&chemistry[s.member].family==f);
        int i=0;
        for(int z=1;z<=ELEMENTS;z++){
            if(chemistry[z].family!=f)continue;
            click(59+71*(i%10),208+33*(i/10),PICK_MEMBER);
            assert(s.page==FAMILY&&s.member==z);
            assert(!seen[z]++);
            if(f==ALKALI)assert(chemistry[z].col==1&&z!=1&&chemistry[z].shell[chemistry[z].row-1]==1);
            if(z==11)assert(!cairo_surface_write_to_png(canvas,"tests/alkali.png"));
            if(z==30)assert(!cairo_surface_write_to_png(canvas,"tests/transisi.png"));
            if(z==118)assert(!cairo_surface_write_to_png(canvas,"tests/mulia.png"));
            i++;
        }
        assert(i==expected[f]);
        int end=s.member;
        key(&s,XK_Right,0);
        assert(s.member<end&&chemistry[s.member].family==f);
        key(&s,XK_Left,0);assert(s.member==end);
        key(&s,XK_F1,0);key(&s,XK_F2,0);key(&s,XK_Escape,0);
        assert(s.page==FAMILY&&s.member==end);
        click(620,221+33*((i+9)/10),SHOW_DETAIL);
        assert(s.page==MEMBER_DETAIL&&s.member==end);
        click(660,54,MEMBER_STEP);assert(s.member<end&&chemistry[s.member].family==f);
        click(75,290,BACK);assert(s.page==FAMILY);
        click(42,15,BACK);assert(s.page==PERIODIC&&s.element==1);
    }
    for(int z=1;z<=ELEMENTS;z++)assert(seen[z]==1);
    key(&s,'j',0);assert(s.page==FAMILY&&s.member==1);
    key(&s,XK_Tab,0);assert(chemistry[s.member].family==HALOGEN);
    key(&s,XK_Up,0);assert(s.member==1);
    key(&s,XK_Escape,0);render();
    click(323,233,SHOW_DETAIL);assert(s.element==26);
    click(82,288,SHOW_FAMILY);assert(s.member==26&&s.page==FAMILY);
    key(&s,XK_Right,0);assert(s.member==27);
    key(&s,XK_Return,0);assert(s.page==MEMBER_DETAIL);
    key(&s,XK_Escape,0);key(&s,XK_Escape,0);
    assert(s.page==DETAIL&&s.element==26);
    key(&s,XK_Escape,0);key(&s,XK_Escape,0);
    assert(s.page==TASK&&!memcmp(&before,&s.lesson,sizeof before));
}
static void quizzes(void){
    for(int app=MATH;app<=SCIENCE;app++)for(int t=0;t<3;t++){
        init_state(&s,NULL);
        key(&s,'1'+app,0);
        for(int j=0;j<t;j++)key(&s,XK_Tab,0);
        assert(s.lesson.topic==t);
        for(int run=0;run<12;run++){
            key(&s,XK_F5,0);
            for(int i=0;i<ROUNDS;i++){
                Question *q=&s.lesson.q;
                key(&s,XK_Return,0);
                assert(q->correct>=0&&q->correct<4&&q->picked==-1&&s.lesson.round==i);
                for(int a=0;a<4;a++){
                    assert(q->choice[a][0]);
                    for(int b=0;b<a;b++)assert(strcmp(q->choice[a],q->choice[b]));
                }
                if(app==MATH){
                    int a,b,v=atoi(q->choice[q->correct]);
                    if(t==1){int d;assert(sscanf(q->title,"%d/%d = ?/%d",&a,&b,&d)==3&&a*d==v*b);}
                    if(t==2)assert(sscanf(q->title,"%d%% dari %d",&a,&b)==2&&a*b==v*100);
                    if(!t){
                        char op[8];assert(sscanf(q->title,"%d %7s %d",&a,op,&b)==3);
                        assert(v==(!strcmp(op,"+")?a+b:!strcmp(op,"−")?a-b:!strcmp(op,"×")?a*b:a/b));
                    }
                }
                if(!run)render();
                key(&s,'1'+(q->correct+(run%2))%4,0);
                key(&s,'1'+q->correct,0);
                if(!run)render();
                key(&s,XK_Return,0);
            }
            assert(s.page==SUMMARY&&s.lesson.score==(run%2?0:10)&&s.history[app].best[t]==100);
            if(!run)render();
        }
    }
}
static void routes(void){
    for(int t=0;t<3;t++){
        init_state(&s,NULL);key(&s,'5',0);
        action(&s,TOPIC,t);
        key(&s,XK_Left,0);key(&s,XK_Return,0);
        assert(s.lesson.blocked==1);key(&s,XK_BackSpace,0);
        const char *route=((const char*[]){"UUUUURRRRR","UUUUURRDDRRUUR","RRUUUUURRR"})[t];
        while(*route){
            int k=*route=='U'?XK_Up:*route=='D'?XK_Down:XK_Right;
            key(&s,k,0);route++;
        }
        render();key(&s,XK_Return,0);
        assert(s.lesson.complete&&s.history[LOGIC].best[t]==100);render();
    }
}
int main(void){
    canvas=cairo_image_surface_create(CAIRO_FORMAT_RGB16_565,WIDTH,HEIGHT);
    menu();gallery();periodic();families();quizzes();routes();
    cairo_surface_destroy(canvas);
    puts("OK: 10 jenis dan 118 kartu unsur, launcher, riwayat, 12 topik kuis, 3 lintasan.");
    return 0;
}
