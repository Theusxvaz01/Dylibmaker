#include <stdio.h>
#include <dlfcn.h>
#include <objc/runtime.h>

static int (*orig_setTargetFrameRate)(int) = NULL;
static int (*orig_vSyncCount)(int) = NULL;
static int (*orig_shadows)(int) = NULL;
static void (*orig_antiAliasing)(int) = NULL;

static int hooked_targetFPS(int fps) {
    return orig_setTargetFrameRate ? orig_setTargetFrameRate(60) : 0;
}

static int hooked_vsync(int v) {
    return orig_vSyncCount ? orig_vSyncCount(0) : 0;
}

static int hooked_shadows(int q) {
    return orig_shadows ? orig_shadows(0) : 0;
}

static void hooked_aa(int a) {
    if (orig_antiAliasing) orig_antiAliasing(0);
}

__attribute__((constructor))
static void tweak_init(void) {
    void *h = dlopen(NULL, RTLD_NOW);
    if (!h) return;

    orig_setTargetFrameRate = dlsym(h, "UnityEngine_Application_set_targetFrameRate");
    orig_vSyncCount = dlsym(h, "UnityEngine_QualitySettings_set_vSyncCount");
    orig_shadows = dlsym(h, "UnityEngine_QualitySettings_set_shadows");
    orig_antiAliasing = dlsym(h, "UnityEngine_QualitySettings_set_antiAliasing");

    fprintf(stderr, "[WC] dylib loaded | fps=%p vsync=%p shadows=%p aa=%p\n",
        orig_setTargetFrameRate, orig_vSyncCount, orig_shadows, orig_antiAliasing);
}
