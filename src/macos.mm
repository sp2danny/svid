#import <Cocoa/Cocoa.h>
#include <dispatch/dispatch.h>
#include <thread>

int play();

int run_macos_player() {
    @autoreleasepool {
        [NSApplication sharedApplication];
        int status = 1;
        std::thread worker([&status] {
            status = play();
            dispatch_async(dispatch_get_main_queue(), ^{
                [NSApp stop:nil];
                // Wake the event loop even when no window is open.
                NSEvent* event = [NSEvent otherEventWithType:NSEventTypeApplicationDefined
                    location:NSZeroPoint modifierFlags:0 timestamp:0 windowNumber:0
                    context:nil subtype:0 data1:0 data2:0];
                [NSApp postEvent:event atStart:NO];
            });
        });
        [NSApp run];
        worker.join();
        return status;
    }
}
