/*
 * SPDX-License-Identifier: MIT
 *
 * vkr_objc_guard (vkr_common.h): an Objective-C exception from the host's
 * Vulkan ends one guest context, not the process. From iSH-AOK's venus fork.
 */

#import <Foundation/Foundation.h>

#include "vkr_common.h"

bool
vkr_objc_guard(void (*fn)(void *), void *arg)
{
   @try {
      fn(arg);
   } @catch (NSException *e) {
      vkr_log("host Vulkan raised %s: %s; the context is lost", e.name.UTF8String,
              e.reason.UTF8String);
      return false;
   }
   return true;
}
