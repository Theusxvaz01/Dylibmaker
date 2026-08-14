/*
 * Sample dylib tweak for iOS
 * This hooks NSLog to add a prefix — replace with your own code.
 * Compile: the GitHub Actions workflow compiles this automatically.
 * Use in ESign: Injection → select the .dylib
 */

#include <stdio.h>
#include <dlfcn.h>
#include <objc/runtime.h>

/* Constructor — runs when the dylib is loaded */
__attribute__((constructor))
static void tweak_init(void) {
    /* Your initialization code here */
    fprintf(stderr, "[tweak] dylib loaded successfully\n");
}

/*
 * Example: hook NSLog
 * Uncomment to intercept all NSLog calls
 */

// static void (*orig_NSLog)(id self, SEL _cmd, id format, ...) = NULL;
//
// static void hook_NSLog(id self, SEL _cmd, id format, ...) {
//     /* Add prefix to all NSLog output */
//     orig_NSLog(self, _cmd, format);
// }
//
// __attribute__((constructor))
// static void hook_init(void) {
//     Method m = class_getInstanceMethod(objc_getClass("NSObject"), sel_registerName("log:"));
//     if (m) {
//         orig_NSLog = (void *)method_getImplementation(m);
//         method_setImplementation(m, (IMP)hook_NSLog);
//     }
// }
