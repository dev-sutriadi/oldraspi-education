/* Development only. Compile with pkg-config --cflags --libs librsvg-2.0.
 * Each file contains 96x96 RGB565 pixels in little-endian row order. */
#include <stdio.h>
#include <cairo.h>
#include <librsvg/rsvg.h>
enum { SIDE=96 };
int main(int argc,char **argv){
    if(argc!=3)return 1;
    RsvgHandle *svg=rsvg_handle_new_from_file(argv[1],NULL);
    if(!svg)return 2;
    cairo_surface_t *image=cairo_image_surface_create(CAIRO_FORMAT_RGB16_565,SIDE,SIDE);
    cairo_t *cr=cairo_create(image);
    cairo_set_source_rgb(cr,1,1,1);
    cairo_paint(cr);
    RsvgRectangle bounds={0,0,SIDE,SIDE};
    if(!rsvg_handle_render_document(svg,cr,&bounds,NULL)||cairo_status(cr))return 3;
    cairo_surface_flush(image);
    FILE *f=fopen(argv[2],"wb");
    if(!f)return 4;
    for(int y=0;y<SIDE;y++){
        const unsigned short *row=(const unsigned short *)(cairo_image_surface_get_data(image)
                                      +y*cairo_image_surface_get_stride(image));
        for(int x=0;x<SIDE;x++){
            fputc(row[x]&255,f);
            fputc(row[x]>>8,f);
        }
    }
    int failed=ferror(f);
    g_object_unref(svg);
    cairo_destroy(cr);
    cairo_surface_destroy(image);
    return fclose(f)||failed;
}
