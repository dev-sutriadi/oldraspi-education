#define _POSIX_C_SOURCE 200809L
#include "ui.h"
#include <cairo-xlib.h>
#include <X11/Xutil.h>
#include <time.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

static int directory(char *path){
    const char *base=getenv("XDG_CONFIG_HOME"), *home=getenv("HOME");
    if(!base || *base!='/'){
        if(!home || snprintf(path,1024,"%s/.config",home)>=1024)return 0;
    }else if(snprintf(path,1024,"%s",base)>=1024)return 0;
    if(mkdir(path,0700) && errno!=EEXIST)return 0;
    if(strlen(path)+18>=1024)return 0;
    strcat(path,"/ruztpi-education");
    return !mkdir(path,0700)||errno==EEXIST;
}
static int run(State *s,cairo_surface_t *buf){
    Display *d=XOpenDisplay(NULL);
    if(!d){fprintf(stderr,"Tidak dapat membuka X11. Periksa DISPLAY.\n");return 1;}
    int screen=DefaultScreen(d);
    Window win=XCreateSimpleWindow(d,RootWindow(d,screen),0,0,WIDTH,HEIGHT,0,0,0);
    XSizeHints hints={.flags=PMinSize|PMaxSize,.min_width=WIDTH,.min_height=HEIGHT,
                     .max_width=WIDTH,.max_height=HEIGHT};
    XSetWMNormalHints(d,win,&hints);
    XStoreName(d,win,"Ruztpi Education");
    Atom close_msg=XInternAtom(d,"WM_DELETE_WINDOW",False);
    XSetWMProtocols(d,win,&close_msg,1);
    XSelectInput(d,win,KeyPressMask|ButtonPressMask|ExposureMask);
    cairo_surface_t *out=cairo_xlib_surface_create(d,win,DefaultVisual(d,screen),WIDTH,HEIGHT);
    cairo_t *display=cairo_create(out);
    XMapWindow(d,win);
    int last=-1,dirty=1;
    Time prev=0;
    while(!s->quit){
        XEvent e;
        XNextEvent(d,&e);
        if(e.type==ClientMessage && (Atom)e.xclient.data.l[0]==close_msg)break;
        if(e.type==Expose){
            if(e.xexpose.count)continue;
        }else if(e.type==KeyPress){
            KeySym sym;
            char bytes[8];
            int n=XLookupString(&e.xkey,bytes,sizeof bytes,&sym,NULL);
            if(n==1 && bytes[0]>=32 && bytes[0]<127)sym=(unsigned char)bytes[0];
            key(s,(int)sym,e.xkey.state&ControlMask);
            last=-1;dirty=1;
        }else if(e.type==ButtonPress && e.xbutton.button==Button1){
            Button b=hit(e.xbutton.x,e.xbutton.y);
            if(!b.what){last=-1;continue;}
            int twice=b.what==SELECT && b.value==last && e.xbutton.time-prev<450;
            action(s,b.what,b.value);
            last=b.what==SELECT&&!twice?b.value:-1;
            if(twice)action(s,OPEN,0);
            prev=e.xbutton.time;dirty=1;
        }else continue;
        if(s->quit)break;
        if(dirty){save_state(s);paint(s,buf);dirty=0;}
        cairo_set_source_surface(display,buf,0,0);
        cairo_paint(display);
        cairo_surface_flush(out);
        XFlush(d);
        if(cairo_status(display)!=CAIRO_STATUS_SUCCESS)break;
    }
    int failed=cairo_status(display)!=CAIRO_STATUS_SUCCESS;
    cairo_destroy(display);cairo_surface_destroy(out);
    XDestroyWindow(d,win);XCloseDisplay(d);
    return failed;
}
int main(int argc,char **argv){
    State s;
    int preview=argc>=3&&!strcmp(argv[1],"--preview");
    const char *id=NULL;
    if(argc==2&&!strcmp(argv[1],"--list")){
        for(int i=0;i<COUNT;i++)printf("%s\t%s\n",catalog[i].id,catalog[i].name);
        return 0;
    }
    if(argc==2&&!strcmp(argv[1],"--version")){puts(VERSION);return 0;}
    if(preview&&argc<=4)id=argc==4?argv[3]:NULL;
    else if(argc==3&&!strcmp(argv[1],"--app"))id=argv[2];
    else if(argc!=1){
        puts("ruztpi-education [--list | --version | --app ID | --preview FILE.png [ID]]");
        return argc==2&&!strcmp(argv[1],"--help")?0:2;
    }
    char path[1024];
    init_state(&s,!preview&&directory(path)?path:NULL);
    if(preview)s.persist=1;
    srand(preview?42u:(unsigned)time(NULL)^getpid());
    if(id){
        int i=0;
        while(i<COUNT&&strcmp(id,catalog[i].id))i++;
        if(i==COUNT){fprintf(stderr,"ID tidak dikenal. Gunakan --list.\n");return 2;}
        s.selected=i;action(&s,OPEN,0);
    }
    cairo_surface_t *buf=cairo_image_surface_create(CAIRO_FORMAT_RGB16_565,WIDTH,HEIGHT);
    if(cairo_surface_status(buf)!=CAIRO_STATUS_SUCCESS){cairo_surface_destroy(buf);return 1;}
    int status;
    if(preview){
        paint(&s,buf);
        status=cairo_surface_write_to_png(buf,argv[2]);
        if(status)fprintf(stderr,"%s\n",cairo_status_to_string(status));
    }else status=run(&s,buf);
    cairo_surface_destroy(buf);
    return status;
}
