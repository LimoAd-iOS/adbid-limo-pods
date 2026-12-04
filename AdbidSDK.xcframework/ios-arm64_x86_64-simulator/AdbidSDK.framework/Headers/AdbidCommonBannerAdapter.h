//
//  AdbidCommonBannerAdapter.h
//  AdbidSDK
//

#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidCommonAdapter.h>
#import <AdbidSDK/AdbidCommonBannerAdapterBridge.h>

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonBannerAdapter <AdbidCommonAdapter>

- (void)adapter_setBannerBridge:(id<AdbidCommonBannerAdapterBridge>)bridge;

- (nullable UIView *)adapter_bannerView;

@end

NS_ASSUME_NONNULL_END
