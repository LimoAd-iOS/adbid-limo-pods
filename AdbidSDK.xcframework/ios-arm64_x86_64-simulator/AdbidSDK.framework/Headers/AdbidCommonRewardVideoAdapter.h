//
//  AdbidCommonRewardVideoAdapter.h
//  AdbidSDK
//

#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidCommonAdapter.h>
#import <AdbidSDK/AdbidCommonRewardVideoAdapterBridge.h>

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonRewardVideoAdapter <AdbidCommonAdapter>

- (void)adapter_setRewardVideoBridge:(id<AdbidCommonRewardVideoAdapterBridge>)bridge;

- (void)adapter_showAdFromRootViewController:(UIViewController *)rootViewController;

@end

NS_ASSUME_NONNULL_END
