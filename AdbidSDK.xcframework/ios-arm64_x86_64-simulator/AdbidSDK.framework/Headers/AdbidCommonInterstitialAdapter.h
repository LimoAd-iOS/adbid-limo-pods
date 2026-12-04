//
//  AdbidCommonInterstitialAdapter.h
//  AdbidSDK
//

#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidCommonAdapter.h>
#import <AdbidSDK/AdbidCommonInterstitialAdapterBridge.h>

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonInterstitialAdapter <AdbidCommonAdapter>

- (void)adapter_setInterstitialBridge:(id<AdbidCommonInterstitialAdapterBridge>)bridge;

- (void)adapter_showAdFromRootViewController:(UIViewController *)rootViewController;

@end

NS_ASSUME_NONNULL_END
