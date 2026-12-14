// RUN: %clang_cc1 -triple thumbv7-apple-ios6.0.0 -mavailability-target-version=17.0 -fsyntax-only -verify %s
// RUN: %clang_cc1 -triple thumbv7-apple-ios6.0.0 -fsyntax-only -verify=deploy %s

extern void newAPI(void) __attribute__((availability(ios, introduced = 17.0))); // deploy-note {{'newAPI' has been marked as being introduced in iOS 17.0 here, but the deployment target is iOS 6.0.0}}

void guarded(void) {
  if (__builtin_available(ios 17.0, *))
    newAPI();
}

void unguarded(void) {
  newAPI(); // deploy-warning {{'newAPI' is only available on iOS 17.0 or newer}} deploy-note 0+ {{}}
}

// expected-no-diagnostics
