#pragma once
#import <Foundation/Foundation.h>

static inline void velo_ios_http_post_async(const char *url_str, const char *api_key, const char *json_body) {
    if (!url_str || !api_key || !json_body) return;
    @autoreleasepool {
        NSString *urlNs = [NSString stringWithUTF8String:url_str];
        if (!urlNs) return;
        NSURL *url = [NSURL URLWithString:urlNs];
        if (!url) return;
        NSMutableURLRequest *req = [NSMutableURLRequest requestWithURL:url];
        [req setHTTPMethod:@"POST"];
        [req setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
        NSString *keyNs = [NSString stringWithUTF8String:api_key];
        if (keyNs) {
            [req setValue:keyNs forHTTPHeaderField:@"X-API-Key"];
        }
        NSData *bodyData = [NSData dataWithBytes:json_body length:strlen(json_body)];
        [req setHTTPBody:bodyData];

        NSURLSessionDataTask *task = [[NSURLSession sharedSession] dataTaskWithRequest:req
            completionHandler:^(NSData * _Nullable data, NSURLResponse * _Nullable response, NSError * _Nullable error) {
                // Completed in background
            }];
        [task resume];
    }
}

static inline int velo_ios_http_post(const char *url_str, const char *api_key, const char *json_body) {
    if (!url_str || !api_key || !json_body) return 0;
    @autoreleasepool {
        NSString *urlNs = [NSString stringWithUTF8String:url_str];
        if (!urlNs) return 0;
        NSURL *url = [NSURL URLWithString:urlNs];
        if (!url) return 0;
        NSMutableURLRequest *req = [NSMutableURLRequest requestWithURL:url];
        [req setHTTPMethod:@"POST"];
        [req setValue:@"application/json" forHTTPHeaderField:@"Content-Type"];
        NSString *keyNs = [NSString stringWithUTF8String:api_key];
        if (keyNs) {
            [req setValue:keyNs forHTTPHeaderField:@"X-API-Key"];
        }
        NSData *bodyData = [NSData dataWithBytes:json_body length:strlen(json_body)];
        [req setHTTPBody:bodyData];

        dispatch_semaphore_t sem = dispatch_semaphore_create(0);
        __block int success = 0;
        NSURLSessionDataTask *task = [[NSURLSession sharedSession] dataTaskWithRequest:req
            completionHandler:^(NSData * _Nullable data, NSURLResponse * _Nullable response, NSError * _Nullable error) {
                if (!error && [(NSHTTPURLResponse *)response statusCode] == 200) {
                    success = 1;
                }
                dispatch_semaphore_signal(sem);
            }];
        [task resume];
        dispatch_semaphore_wait(sem, dispatch_time(DISPATCH_TIME_NOW, (int64_t)(1 * NSEC_PER_SEC)));
        return success;
    }
}
