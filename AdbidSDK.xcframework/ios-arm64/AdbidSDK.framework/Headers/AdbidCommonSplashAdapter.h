//
//  AdbidCommonSplashAdapter.h
//  AdbidSDK
//

#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidCommonAdapter.h>
#import <AdbidSDK/AdbidCommonSplashAdapterBridge.h>

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonSplashAdapter <AdbidCommonAdapter>

- (void)adapter_setSplashBridge:(id<AdbidCommonSplashAdapterBridge>)bridge;

- (void)adapter_showAdInWindow:(UIWindow *)window;

@end

NS_ASSUME_NONNULL_END
