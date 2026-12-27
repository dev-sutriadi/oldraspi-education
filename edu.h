#ifndef RUZTPI_EDU_H
#define RUZTPI_EDU_H
#include <stddef.h>
#include <stdbool.h>

enum App { MATH, LANGUAGE, EARTH, SCIENCE, LOGIC, COUNT };
enum ScreenId { HOME, TASK, HELP, SUMMARY, GALLERY, CREDITS, PERIODIC, DETAIL, FAMILY, MEMBER_DETAIL };
enum Filter { ALL, STARRED, RECENT, KNOWLEDGE, SKILLS, FILTERS };
enum Action { NONE, SELECT, OPEN, FILTER, STAR, BACK, SHOW_HELP, SHOW_CREDITS, EXIT_APP, TOPIC,
              ANSWER, NEXT, RESTART, MOVE, UNDO, RUN, SHOW_GALLERY, GOTO_PAGE,
              SHOW_TABLE, SHOW_DETAIL, SHOW_FAMILY, PICK_MEMBER, MEMBER_STEP };
enum FamilyId { ALKALI, ALKALINE, TRANSITION, POST_TRANSITION, METALLOID,
                NONMETAL, HALOGEN, NOBLE, LANTHANIDE, ACTINIDE, FAMILIES };
enum { ELEMENTS=118, PER_PAGE=12, ATLAS_PAGES=(ELEMENTS+PER_PAGE-1)/PER_PAGE };
enum { WIDTH=760, HEIGHT=510, ROUNDS=10, MAX_STEPS=40, BOARD=6 };
typedef struct {
    unsigned char row, col, family, shell[7];
    const char *weight, *configuration, *melt, *boil, *year;
} Element;
extern const Element chemistry[ELEMENTS+1];
extern const char *const notes[ELEMENTS+1];
typedef struct {
    const char *id, *name, *description, *topics[3];
    int group;
} Module;
extern const Module catalog[COUNT];
extern const char *filters[FILTERS];

typedef struct {
    unsigned favorite, last, best[3];
} Progress;
typedef struct {
    char title[120], prompt[112], explain[144], choice[4][64];
    int correct, flag, picked;
} Question;
typedef struct {
    int app, topic, round, score, complete;
    Question q;
    int order[32];
    int steps[MAX_STEPS], nsteps, reached, x, y, blocked;
} Lesson;
typedef struct {
    int page, gallery, previous, detail_origin, element, selected, filter, quit, persist, dirty;
    int member, family_origin;
    unsigned serial;
    Progress history[COUNT];
    Lesson lesson;
    char path[1024];
} State;
void init_state(State *s, const char *config);
void save_state(State *s);
int visible(const State *s, int *ids);
void action(State *s, int what, int value);
void key(State *s, int k, int ctrl);
int wall(int level,int x,int y);
void begin(Lesson *l,int app,int topic);
void answer(State *s,int choice);
void advance(State *s);
void travel(State *s);
void record_result(State *s,int value);
#endif
