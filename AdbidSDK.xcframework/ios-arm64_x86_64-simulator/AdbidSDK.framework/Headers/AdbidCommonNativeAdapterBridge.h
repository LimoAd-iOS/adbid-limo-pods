//
//  AdbidCommonNativeAdapterBridge.h
//  AdbidSDK
//
//  信息流适配器把渠道状态回传给聚合层。自渲染和模版共用。
//

#import <Foundation/Foundation.h>
#import <AdbidSDK/AdbidNativeObj.h>
@protocol AdbidCommonNativeAdapter;

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonNativeAdapterBridge <NSObject>

- (void)native_didLoadAdWithAdapter:(id<AdbidCommonNativeAdapter>)adapter price:(NSInteger)price extra:(AdbidNativeObj*)extra;

- (void)native_failedToLoadAdWithAdapter:(id<AdbidCommonNativeAdapter>)adapter error:(NSError *)error;

- (void)native_didAdExposuredWithAdapter:(id<AdbidCommonNativeAdapter>)adapter;

- (void)native_failedToShowAdWithAdapter:(id<AdbidCommonNativeAdapter>)adapter error:(NSError *)error;

- (void)native_didAdClickedWithAdapter:(id<AdbidCommonNativeAdapter>)adapter;

- (void)native_didAdClosedWithAdapter:(id<AdbidCommonNativeAdapter>)adapter;

@end

NS_ASSUME_NONNULL_END
