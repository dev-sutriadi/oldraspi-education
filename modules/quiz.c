#include "../edu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Shared decks, so edits to a word also apply to reverse and spelling practice. */
static const char *const words[][2]={
 {"book","buku"},{"library","perpustakaan"},{"pencil","pensil"},{"teacher","guru"},
 {"mountain","gunung"},{"river","sungai"},{"cloud","awan"},{"window","jendela"},
 {"garden","kebun"},{"star","bintang"},{"tree","pohon"},{"island","pulau"},
 {"butterfly","kupu-kupu"},{"rainbow","pelangi"},{"bridge","jembatan"},{"ocean","samudra"},
 {"school","sekolah"},{"ship","kapal"},{"bread","roti"},{"morning","pagi"}
};
/* Order corresponds to the original flag diagrams in draw.c. */
static const char *const places[][2]={
 {"Indonesia","Jakarta"},{"Jepang","Tokyo"},{"Prancis","Paris"},{"Italia","Roma"},
 {"Jerman","Berlin"},{"India","New Delhi"},{"Belanda","Amsterdam"},{"Bangladesh","Dhaka"},
 {"Swedia","Stockholm"},{"Finlandia","Helsinki"},{"Denmark","Kopenhagen"},{"Austria","Wina"}
};
static const char *const elements[][2]={
 {"H","Hidrogen"},{"He","Helium"},{"C","Karbon"},{"N","Nitrogen"},{"O","Oksigen"},
 {"Na","Natrium"},{"Fe","Besi"},{"Au","Emas"},{"Ag","Perak"},{"Cu","Tembaga"},
 {"Ca","Kalsium"},{"K","Kalium"},{"Al","Aluminium"},{"Zn","Seng"},{"Cl","Klorin"}
};
static const char *const space[][2]={
 {"Planet terdekat dengan Matahari","Merkurius"},{"Planet kedua dari Matahari","Venus"},
 {"Planet tempat kita tinggal","Bumi"},{"Planet berjuluk Planet Merah","Mars"},
 {"Planet terbesar di tata surya","Jupiter"},{"Planet keenam dari Matahari","Saturnus"},
 {"Planet ketujuh dari Matahari","Uranus"},{"Planet terjauh dari Matahari","Neptunus"},
 {"Satelit alami Bumi","Bulan"},{"Bintang pusat tata surya","Matahari"}
};
static const char *const units[][2]={
 {"Panjang","meter"},{"Massa","kilogram"},{"Waktu","sekon"},{"Kuat arus listrik","ampere"},
 {"Suhu termodinamik","kelvin"},{"Gaya","newton"},{"Energi","joule"},{"Daya","watt"},
 {"Frekuensi","hertz"},{"Tekanan","pascal"},{"Tegangan listrik","volt"},{"Hambatan listrik","ohm"}
};
#define LEN(a) ((int)(sizeof(a)/sizeof((a)[0])))
#define DECK(a) {(a),LEN(a)}
typedef struct { const char *const (*pair)[2]; int n; } Deck;
static Deck deck(const Lesson *l){
    static const Deck subjects[]={DECK(elements),DECK(space),DECK(units)};
    if(l->app==LANGUAGE)return (Deck)DECK(words);
    if(l->app==EARTH)return (Deck)DECK(places);
    return subjects[l->topic];
}
static void numbers(Question *q,int t,int i){
    int a=1+rand()%12,b=1+rand()%10,ans;
    if(!t){
        int op=i%4;
        if(op==1 && a<b){int tmp=a;a=b;b=tmp;}
        if(op==3)a*=b;
        ans=op==0?a+b:op==1?a-b:op==2?a*b:a/b;
        strcpy(q->prompt,"Berapakah hasil operasi berikut?");
        snprintf(q->title,sizeof q->title,"%d  %s  %d",a,(const char*[]) {"+","−","×","÷"}[op],b);
    }else if(t==1){
        int den=2+rand()%8;
        int num=1+rand()%(den-1);
        int factor=2+rand()%9;
        ans=num*factor;
        strcpy(q->prompt,"Lengkapi pecahan yang senilai.");
        snprintf(q->title,sizeof q->title,"%d/%d  =  ?/%d",num,den,den*factor);
        snprintf(q->explain,sizeof q->explain,"Kalikan pembilang dan penyebut dengan %d.",factor);
    }else{
        int percent=(int[]){10,20,25,30,40,50,60,75,80,90}[i%10];
        int total=(1+rand()%10)*20;
        ans=percent*total/100;
        strcpy(q->prompt,"Hitung nilai persentase ini.");
        snprintf(q->title,sizeof q->title,"%d%% dari %d",percent,total);
        snprintf(q->explain,sizeof q->explain,"%d × %d lalu bagi dengan 100.",percent,total);
    }
    int first=ans-(rand()%4);
    if(first<0)first=0;
    int options[4]={first,first+1,first+2,first+3};
    for(int k=3;k>0;k--){int j=rand()%(k+1),tmp=options[j];options[j]=options[k];options[k]=tmp;}
    for(int k=0;k<4;k++){
        if(options[k]==ans)q->correct=k;
        snprintf(q->choice[k],sizeof q->choice[k],"%d",options[k]);
    }
}
static void question(Lesson *l){
    Question *q=&l->q;
    *q=(Question){.picked=-1,.flag=-1,.correct=rand()%4};
    int i=l->order[l->round],t=l->topic;
    if(l->app==MATH){numbers(q,t,i);return;}
    Deck d=deck(l);
    int reverse=(l->app==LANGUAGE && t!=0) || (l->app==EARTH && t!=1);
    const char *left=d.pair[i][0],*right=d.pair[i][1];
    const char *prompt;
    if(l->app==LANGUAGE){
        prompt=t==0?"Apa artinya dalam bahasa Indonesia?":t==1?"Pilih kata dalam bahasa Inggris.":"Susun huruf ini menjadi kata bahasa Inggris.";
    }else if(l->app==EARTH){
        prompt=t==0?"Bendera negara manakah ini?":t==1?"Apa nama ibu kota negara ini?":"Kota ini ibu kota negara mana?";
        if(t==0)q->flag=i;
    }else prompt=t==0?"Apa nama unsur dengan lambang ini?":t==1?"Pilih benda langit yang tepat.":"Apa satuan SI untuk besaran ini?";
    strcpy(q->prompt,prompt);
    strcpy(q->title,reverse?right:left);
    snprintf(q->explain,sizeof q->explain,"%s  /  %s",left,right);
    if(l->app==LANGUAGE && t==2){
        strcpy(q->title,left);
        for(int j=(int)strlen(left)-1;j>0;j--){
            int k=rand()%(j+1);char tmp=q->title[j];q->title[j]=q->title[k];q->title[k]=tmp;
        }
        if(!strcmp(left,q->title)){size_t n=strlen(left);memmove(q->title,left+1,n-1);q->title[n-1]=left[0];}
    }
    int pos=(rand()%(d.n-1))+1;
    for(int j=0;j<4;j++){
        int k=i;
        if(j!=q->correct){k=(i+pos)%d.n;pos=pos%(d.n-1)+1;}
        strcpy(q->choice[j],d.pair[k][!reverse]);
    }
}
void begin(Lesson *l,int app,int topic){
    *l=(Lesson){.app=app,.topic=topic,.y=5};
    if(app==LOGIC)return;
    int n=app==MATH?ROUNDS:deck(l).n;
    for(int j=0;j<n;j++)l->order[j]=j;
    for(int j=n-1;j>0;j--){int k=rand()%(j+1),tmp=l->order[j];l->order[j]=l->order[k];l->order[k]=tmp;}
    question(l);
}
void answer(State *s,int choice){
    Lesson *l=&s->lesson;
    if(l->complete||l->q.picked>=0||choice<0||choice>3)return;
    l->q.picked=choice;
    if(choice==l->q.correct)l->score++;
}
void advance(State *s){
    Lesson *l=&s->lesson;
    if(l->q.picked<0 || l->complete)return;
    if(++l->round==ROUNDS){record_result(s,l->score*100/ROUNDS);s->page=SUMMARY;}
    else question(l);
}
