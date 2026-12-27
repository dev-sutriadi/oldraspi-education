#define _POSIX_C_SOURCE 200809L
#include "edu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/stat.h>
#include <X11/keysym.h>

const Module catalog[COUNT]={
    {"hitung","Matematika","Hitung, pecahan, persen",{"Berhitung","Pecahan","Persen"},KNOWLEDGE},
    {"bahasa","Bahasa","Kosakata dan susun kata",{"Inggris ke Indonesia","Indonesia ke Inggris","Susun kata"},KNOWLEDGE},
    {"bumi","Geografi","Bendera dan ibu kota",{"Bendera","Ibu kota","Negara"},KNOWLEDGE},
    {"sains","Sains","Unsur, planet, dan fisika",{"Unsur kimia","Tata surya","Satuan fisika"},KNOWLEDGE},
    {"logika","Logika","Susun perintah robot",{"Lintasan 1","Lintasan 2","Lintasan 3"},SKILLS}
};
const char *filters[FILTERS]={"Semua aplikasi","Favorit","Terakhir dibuka","Pengetahuan","Keterampilan"};

void init_state(State *s,const char *config){
    *s=(State){.page=HOME,.selected=0,.element=1};
    if(!config || !*config || snprintf(s->path,sizeof s->path,"%s/riwayat",config)>=(int)sizeof s->path)return;
    s->persist=1;
    FILE *f=fopen(s->path,"r");
    if(!f)return;
    char id[32],line[160]; Progress p;
    while(fgets(line,sizeof line,f)){
        if(sscanf(line,"%31s %u %u %u %u %u",id,&p.favorite,&p.last,&p.best[0],&p.best[1],&p.best[2])!=6)continue;
        if(p.last>1000000000 || p.favorite>1 || p.best[0]>100 || p.best[1]>100 || p.best[2]>100)continue;
        for(int i=0;i<COUNT;i++)if(!strcmp(id,catalog[i].id)){
            s->history[i]=p;
            if(p.last>s->serial)s->serial=p.last;
        }
    }
    fclose(f);
}

void save_state(State *s){
    if(!s->dirty || !s->persist)return;
    char temp[1050];
    snprintf(temp,sizeof temp,"%s.XXXXXX",s->path);
    int fd=mkstemp(temp);
    if(fd<0){s->persist=0;return;}
    FILE *f=fdopen(fd,"w");
    if(!f){close(fd);unlink(temp);s->persist=0;return;}
    for(int i=0;i<COUNT;i++){
        Progress *p=&s->history[i];
        fprintf(f,"%s %u %u %u %u %u\n",catalog[i].id,p->favorite,p->last,p->best[0],p->best[1],p->best[2]);
    }
    int failed=ferror(f);
    if(fclose(f)||failed||rename(temp,s->path)){unlink(temp);s->persist=0;}
    else s->dirty=0;
}
int visible(const State *s,int *ids){
    int n=0;
    for(int i=0;i<COUNT;i++){
        const Progress *p=&s->history[i];
        if(s->filter==STARRED && !p->favorite)continue;
        if(s->filter==RECENT && !p->last)continue;
        if(s->filter>=KNOWLEDGE && s->filter!=catalog[i].group)continue;
        int at=n++;
        if(s->filter==RECENT)while(at>0 && s->history[ids[at-1]].last<p->last){
            ids[at]=ids[at-1];at--;
        }
        ids[at]=i;
    }
    return n;
}
static void select_filter(State *s,int which){
    int ids[COUNT];
    s->filter=which;
    s->selected=visible(s,ids)?ids[0]:-1;
}
void record_result(State *s,int value){
    Lesson *l=&s->lesson;
    unsigned *best=&s->history[l->app].best[l->topic];
    if((unsigned)value>*best){*best=(unsigned)value;s->dirty=1;}
    l->complete=1;
}
void action(State *s,int what,int value){
    Lesson *l=&s->lesson;
    switch(what){
    case FILTER: select_filter(s,value);break;
    case SELECT: s->selected=value;break;
    case STAR:
        if(s->selected>=0){
            s->history[s->selected].favorite^=1;s->dirty=1;
            if(s->filter==STARRED)select_filter(s,STARRED);
        }
        break;
    case OPEN:
        if(s->selected<0)break;
        s->page=TASK;
        s->history[s->selected].last=++s->serial;s->dirty=1;
        begin(l,s->selected,0);break;
    case EXIT_APP: s->quit=1;break;
    case SHOW_HELP:case SHOW_CREDITS:{
        int target=what==SHOW_HELP?HELP:CREDITS;
        if(s->page!=HELP&&s->page!=CREDITS)s->previous=s->page;
        s->page=s->page==target?s->previous:target;
        break;
    }
    case SHOW_TABLE:
        if((s->page==TASK&&l->app==SCIENCE&&l->topic==0)||s->page==GALLERY)
            s->page=PERIODIC;
        break;
    case SHOW_FAMILY:
        if(value<0||value>=FAMILIES)break;
        if(s->page==PERIODIC||s->page==DETAIL)s->family_origin=s->page;
        else if(s->page!=FAMILY)break;
        s->page=FAMILY;
        if(chemistry[s->element].family==value)s->member=s->element;
        else for(int z=1;z<=ELEMENTS;z++){
            if(chemistry[z].family==value){s->member=z;break;}
        }
        break;
    case PICK_MEMBER:
        if(s->page==FAMILY&&value>=1&&value<=ELEMENTS&&
           chemistry[value].family==chemistry[s->member].family)s->member=value;
        break;
    case MEMBER_STEP:
        if((s->page==FAMILY||s->page==MEMBER_DETAIL)&&(value==1||value==-1)){
            int z=s->member;
            do{
                z+=value;
                if(z>ELEMENTS)z=1;
                if(z<1)z=ELEMENTS;
            }while(chemistry[z].family!=chemistry[s->member].family);
            s->member=z;
        }
        break;
    case SHOW_DETAIL:
        if(s->page==FAMILY&&value==s->member){s->page=MEMBER_DETAIL;break;}
        if(value<1||value>ELEMENTS)break;
        if(s->page==PERIODIC||(s->page==GALLERY&&s->gallery<ATLAS_PAGES)){
            s->detail_origin=s->page;
            s->page=DETAIL;
        }
        if(s->page==DETAIL)s->element=value;
        break;
    case SHOW_GALLERY:
        if(s->page==PERIODIC){s->page=GALLERY;s->gallery=(s->element-1)/PER_PAGE;break;}
        if(s->page==TASK && l->app==SCIENCE && l->topic==0){s->page=GALLERY;s->gallery=0;}
        break;
    case GOTO_PAGE:
        if(s->page==GALLERY&&value>=0&&value<=ATLAS_PAGES)s->gallery=value;
        break;
    case BACK:
        if(s->page==HELP||s->page==CREDITS)s->page=s->previous;
        else if(s->page==MEMBER_DETAIL)s->page=FAMILY;
        else if(s->page==FAMILY)s->page=s->family_origin;
        else if(s->page==DETAIL)s->page=s->detail_origin;
        else if(s->page==GALLERY||s->page==PERIODIC)s->page=TASK;
        else s->page=HOME;
        break;
    case TOPIC:
        if(value!=l->topic || s->page==SUMMARY){begin(l,l->app,value);s->page=TASK;}
        break;
    case RESTART: begin(l,l->app,l->topic);s->page=TASK;break;
    case ANSWER: answer(s,value);break;
    case NEXT: advance(s);break;
    case MOVE:
        if(!l->complete && l->nsteps<MAX_STEPS){
            l->steps[l->nsteps++]=value;l->blocked=0;l->reached=0;l->x=0;l->y=5;
        }break;
    case UNDO:
        if(!l->complete && l->nsteps){l->nsteps--;l->blocked=0;l->reached=0;l->x=0;l->y=5;}
        break;
    case RUN: travel(s);break;
    default: break;
    }
}
static void table_key(State *s,int k,int enter){
    if(enter){action(s,SHOW_DETAIL,s->element);return;}
    if(k=='m'||k=='M'){action(s,SHOW_GALLERY,0);return;}
    if(k==XK_Left&&s->element>1)s->element--;
    if(k==XK_Right&&s->element<ELEMENTS)s->element++;
    if(k!=XK_Up&&k!=XK_Down)return;
    /* Follow the same column, skipping gaps in the short periods. */
    const Element *from=&chemistry[s->element];
    int nearest=10;
    for(int z=1;z<=ELEMENTS;z++){
        const Element *to=&chemistry[z];
        int dist=k==XK_Up?from->row-to->row:to->row-from->row;
        if(to->col==from->col&&dist>0&&dist<nearest){
            s->element=z;
            nearest=dist;
        }
    }
}
void key(State *s,int k,int ctrl){
    Lesson *l=&s->lesson;
    int enter=k==XK_Return||k==XK_KP_Enter;
    if(ctrl && (k=='q'||k=='Q')){s->quit=1;return;}
    if(k==XK_F2){action(s,SHOW_CREDITS,0);return;}
    if(k==XK_F1){action(s,SHOW_HELP,0);return;}
    if(k==XK_Escape){
        if(s->page!=HOME)action(s,BACK,0);
        return;
    }
    if(s->page==HELP||s->page==CREDITS){if(enter)action(s,BACK,0);return;}
    if((s->page==PERIODIC||s->page==DETAIL)&&(k=='j'||k=='J')){
        action(s,SHOW_FAMILY,chemistry[s->element].family);return;
    }
    if(s->page==FAMILY||s->page==MEMBER_DETAIL){
        if(k==XK_Left||k==XK_Right)action(s,MEMBER_STEP,k==XK_Left?-1:1);
        else if(enter&&s->page==FAMILY)action(s,SHOW_DETAIL,s->member);
        else if(enter||(s->page==MEMBER_DETAIL&&(k=='j'||k=='J')))action(s,BACK,0);
        else if(s->page==FAMILY&&(k==XK_Up||k==XK_Down||k==XK_Tab)){
            int family=chemistry[s->member].family;
            action(s,SHOW_FAMILY,(family+(k==XK_Up?-1:1)+FAMILIES)%FAMILIES);
        }
        return;
    }
    if(s->page==DETAIL){
        if(k==XK_Left||k==XK_Right)action(s,SHOW_DETAIL,s->element+(k==XK_Left?-1:1));
        else if(enter)action(s,BACK,0);
        return;
    }
    if(s->page==PERIODIC){table_key(s,k,enter);return;}
    if(k=='t'||k=='T'){action(s,SHOW_TABLE,0);return;}
    if(s->page==GALLERY){
        if(enter||k=='m'||k=='M')action(s,BACK,0);
        else if(k=='1'||k=='2'||k==XK_Tab)
            action(s,GOTO_PAGE,k=='2'||(k==XK_Tab&&s->gallery!=ATLAS_PAGES)?ATLAS_PAGES:0);
        else if(k==XK_Left&&s->gallery<ATLAS_PAGES)action(s,GOTO_PAGE,s->gallery-1);
        else if(k==XK_Right&&s->gallery<ATLAS_PAGES-1)action(s,GOTO_PAGE,s->gallery+1);
        return;
    }
    if(s->page==HOME){
        int ids[COUNT],n=visible(s,ids),i=0;
        while(i<n && ids[i]!=s->selected)i++;
        if(k==XK_Tab)action(s,FILTER,(s->filter+1)%FILTERS);
        else if(k=='f'||k=='F')action(s,STAR,0);
        else if(enter)action(s,OPEN,0);
        else if(k>='1' && k<'1'+n){s->selected=ids[k-'1'];action(s,OPEN,0);}
        else if(n){
            int delta=(k==XK_Up?-2:k==XK_Down?2:k==XK_Left?-1:k==XK_Right?1:0);
            if(i+delta>=0 && i+delta<n)s->selected=ids[i+delta];
        }
        return;
    }
    if(k=='m'||k=='M'){action(s,SHOW_GALLERY,0);return;}
    if(k==XK_Tab){action(s,TOPIC,(l->topic+1)%3);return;}
    if(k==XK_F5){action(s,RESTART,0);return;}
    if(s->page==SUMMARY || l->complete){if(enter)action(s,RESTART,0);return;}
    if(l->app==LOGIC){
        if(enter)action(s,RUN,0);
        else if(k==XK_BackSpace)action(s,UNDO,0);
        else if(k>=XK_Left && k<=XK_Down)action(s,MOVE,k-XK_Left);
    }else{
        if(k>='1'&&k<='4')action(s,ANSWER,k-'1');
        else if(enter)action(s,NEXT,0);
    }
}
