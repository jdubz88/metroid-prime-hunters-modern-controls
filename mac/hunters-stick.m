// Modern Controls for Metroid Prime Hunters: right stick and extra buttons for the official melonDS on a Mac.
// Loaded into melonDS by the launcher. It opens nothing on the network and changes no file; it only writes the
// controller's state to 16 bytes of the emulated DS memory, where the cheat code reads it.
#import <Foundation/Foundation.h>
#import <GameController/GameController.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <stdatomic.h>
#include <stdarg.h>
#include <string.h>
#include <pthread.h>
#include <math.h>

#define RAM 0x400000
#define PAD 0x3F20      // 0x02003F20
#define VERSION 0x3DFC  // 0x02003DFC: not zero while the cheat is loaded
static _Atomic(uint8_t *) ram[4];
static atomic_int rams;
static float sens = 1, invert = 1, dead = .10f;

static int my_shm_open(const char *name, int flags, ...) {
    va_list v; va_start(v, flags); mode_t mode = flags & O_CREAT ? va_arg(v, int) : 0; va_end(v);
    int fd = shm_open(name, flags, mode);
    if (fd >= 0 && !strncmp(name, "/melondsfastmem", 15)) atomic_store(&rams, fd + 1);
    return fd;
}
// melonDS sizes the block right after opening it, and maps it from the start: main memory comes first.
static void *my_mmap(void *at, size_t len, int prot, int flags, int fd, off_t off) {
    void *p = mmap(at, len, prot, flags, fd, off);
    if (p != MAP_FAILED && fd >= 0 && fd + 1 == atomic_load(&rams) && off == 0 && len > RAM) {
        void *m = mmap(NULL, RAM, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
        atomic_store(&rams, 0);
        if (m != MAP_FAILED) for (int i = 0; i < 4; i++) { uint8_t *none = NULL; if (atomic_compare_exchange_strong(&ram[i], &none, m)) break; }
    }
    return p;
}
__attribute__((used, section("__DATA,__interpose"))) static struct { const void *mine, *theirs; } swap[] = {
    { (void *)my_shm_open, (void *)shm_open }, { (void *)my_mmap, (void *)mmap },
};

static void *loop(void *arg) {
    pthread_setname_np("hunters stick"); pthread_set_qos_class_self_np(QOS_CLASS_USER_INTERACTIVE, 0);
    for (;;) @autoreleasepool {
        GCExtendedGamepad *g = GCController.current.extendedGamepad;
        if (!g) for (GCController *c in GCController.controllers) if ((g = c.extendedGamepad)) break;
        int x = -1, y = 0, r[2] = {0, 0};
        if (g) {
            float a = g.rightThumbstick.xAxis.value, b = -g.rightThumbstick.yAxis.value, m = hypotf(a, b);
            if (m > dead) {
                float k = fminf((m - dead) / (.98f - dead), 1) / m * 3584 * sens;   // no jump at the edge of the dead zone
                r[0] = lroundf(a * k); r[1] = lroundf(b * k * invert);
            }
            // the same touch points as on Android; the cheat knows them
            if (g.buttonA.isPressed) x = 85, y = 28;
            else if (g.buttonY.isPressed) x = 118, y = 28;
            else if (g.buttonX.isPressed) x = 230, y = 172;
            else if (g.rightShoulder.isPressed) x = 232, y = 32;
            else if (g.rightThumbstickButton.isPressed) x = 231, y = 30;
            else if (g.leftShoulder.isPressed) x = 128, y = 170;
            else if (g.leftThumbstickButton.isPressed) x = 128, y = 138;
        }
        for (int i = 0; i < 4; i++) {
            uint8_t *p = atomic_load(&ram[i]);
            if (!p || !*(volatile uint32_t *)(p + VERSION)) continue;
            volatile int32_t *w = (volatile int32_t *)(p + PAD);
            w[1] = (x & 0xffff) | y << 16; w[2] = r[0]; w[3] = r[1]; w[0] = 6;
        }
        usleep(1000);
    }
    return NULL;
}
__attribute__((constructor)) static void start(void) {
    const char *s = getenv("HUNTERS_AIM_SPEED"), *i = getenv("HUNTERS_INVERT_Y"), *d = getenv("HUNTERS_DEAD_ZONE");
    if (s) sens = fmaxf(.2f, fminf(atof(s) / 100, 3));
    if (i && atoi(i)) invert = -1;
    if (d) dead = fmaxf(0, fminf(atof(d) / 100, .5f));
    GCController.shouldMonitorBackgroundEvents = NO;
    pthread_t t; pthread_create(&t, NULL, loop, NULL);
}
