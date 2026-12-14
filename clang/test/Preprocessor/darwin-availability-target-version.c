// RUN: %clang_cc1 -triple thumbv7-apple-ios6.0.0 -mavailability-target-version=26.2 -E -dM -o - %s | FileCheck --check-prefix=AVAIL %s
// RUN: %clang_cc1 -triple thumbv7-apple-ios6.0.0 -E -dM -o - %s | FileCheck --check-prefix=DEPLOY %s
// RUN: %clang -target thumbv7-apple-ios6.0.0 -mavailability-target-version=26.2 -E -dM -x c /dev/null | FileCheck --check-prefix=AVAIL %s

// AVAIL-DAG: #define __ENVIRONMENT_OS_VERSION_MIN_REQUIRED__ 260200
// AVAIL-DAG: #define __ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__ 260200
// DEPLOY-DAG: #define __ENVIRONMENT_OS_VERSION_MIN_REQUIRED__ 60000
// DEPLOY-DAG: #define __ENVIRONMENT_IPHONE_OS_VERSION_MIN_REQUIRED__ 60000
