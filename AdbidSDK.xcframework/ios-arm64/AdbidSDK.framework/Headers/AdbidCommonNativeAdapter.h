//
//  AdbidCommonNativeAdapter.h
//  AdbidSDK
//

#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidCommonAdapter.h>
#import <AdbidSDK/AdbidCommonNativeAdapterBridge.h>

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonNativeAdapter <AdbidCommonAdapter>

- (void)adapter_setNativeBridge:(id<AdbidCommonNativeAdapterBridge>)bridge;

@end

NS_ASSUME_NONNULL_END
