// Roda uma ROM de GBA no mGBA sem janela, seguindo um roteiro de teclas, e salva prints.
// Roteiro (stdin), uma instrução por linha:
//   wait N            -> roda N quadros sem teclas
//   press KEYS N      -> segura KEYS (ex.: A, START, UP+RIGHT) por N quadros
//   shot arquivo.ppm  -> salva a tela atual
#include <mgba/core/core.h>
#include <mgba/core/log.h>
#include <mgba-util/vfs.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void nullLog(struct mLogger* l, int c, enum mLogLevel lv, const char* f, va_list a) { (void)l;(void)c;(void)lv;(void)f;(void)a; }
static struct mLogger sLogger = { .log = nullLog };

static int keyBits(const char* s) {
    int k = 0; char buf[128]; strncpy(buf, s, 127); buf[127]=0;
    for (char* t = strtok(buf, "+"); t; t = strtok(NULL, "+")) {
        if (!strcmp(t,"A")) k|=1<<0; else if (!strcmp(t,"B")) k|=1<<1;
        else if (!strcmp(t,"SELECT")) k|=1<<2; else if (!strcmp(t,"START")) k|=1<<3;
        else if (!strcmp(t,"RIGHT")) k|=1<<4; else if (!strcmp(t,"LEFT")) k|=1<<5;
        else if (!strcmp(t,"UP")) k|=1<<6; else if (!strcmp(t,"DOWN")) k|=1<<7;
        else if (!strcmp(t,"R")) k|=1<<8; else if (!strcmp(t,"L")) k|=1<<9;
    }
    return k;
}

int main(int argc, char** argv) {
    if (argc < 2) { fprintf(stderr, "uso: gbashot rom.gba < roteiro\n"); return 1; }
    mLogSetDefaultLogger(&sLogger);
    struct mCore* core = mCoreFind(argv[1]);
    if (!core || !core->init(core)) { fprintf(stderr, "core\n"); return 1; }
    mCoreInitConfig(core, NULL);
    unsigned w, h; core->desiredVideoDimensions(core, &w, &h);
    color_t* buf = calloc(w * h, sizeof(color_t));
    core->setVideoBuffer(core, buf, w);
    if (!mCoreLoadFile(core, argv[1])) { fprintf(stderr, "rom\n"); return 1; }
    core->reset(core);
    char line[256];
    while (fgets(line, sizeof line, stdin)) {
        char cmd[32], a[128]; int n = 0;
        if (sscanf(line, "%31s", cmd) != 1 || cmd[0] == '#') continue;
        if (!strcmp(cmd, "wait") && sscanf(line, "%*s %d", &n) == 1) {
            core->setKeys(core, 0); for (int i = 0; i < n; i++) core->runFrame(core);
        } else if (!strcmp(cmd, "press") && sscanf(line, "%*s %127s %d", a, &n) == 2) {
            core->setKeys(core, keyBits(a)); for (int i = 0; i < n; i++) core->runFrame(core);
            core->setKeys(core, 0);
        } else if (!strcmp(cmd, "shot") && sscanf(line, "%*s %127s", a) == 1) {
            FILE* f = fopen(a, "wb"); fprintf(f, "P6\n%u %u\n255\n", w, h);
            for (unsigned i = 0; i < w * h; i++) {
                uint32_t c = buf[i];
                unsigned char px[3] = { c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF };
                fwrite(px, 1, 3, f);
            }
            fclose(f);
        }
    }
    core->deinit(core);
    return 0;
}
