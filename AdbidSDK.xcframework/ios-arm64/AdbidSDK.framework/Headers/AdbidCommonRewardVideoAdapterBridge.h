//
//  AdbidCommonRewardVideoAdapterBridge.h
//  AdbidSDK
//

#import <Foundation/Foundation.h>
#import <AdbidSDK/AdbidPublicDefine.h>

@protocol AdbidCommonRewardVideoAdapter;
@class AdbidMaterialModel;

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidCommonRewardVideoAdapterBridge <NSObject>

/// 广告数据成功返回。price 单位分，materialModel 为渠道素材（可能为空）。
- (void)rewardVideo_didLoadAdWithAdapter:(id<AdbidCommonRewardVideoAdapter>)adapter
                                   price:(NSInteger)price
                                material:(nullable AdbidMaterialModel *)materialModel;

- (void)rewardVideo_failedToLoadAdWithAdapter:(id<AdbidCommonRewardVideoAdapter>)adapter error:(NSError *)error;

- (void)rewardVideo_didAdExposuredWithAdapter:(id<AdbidCommonRewardVideoAdapter>)adapter;

- (void)rewardVideo_failedToShowAdWithAdapter:(id<AdbidCommonRewardVideoAdapter>)adapter error:(NSError *)error;

- (void)rewardVideo_didAdClickedWithAdapter:(id<AdbidCommonRewardVideoAdapter>)adapter;

- (void)rewardVideo_didAdClosedWithAdapter:(id<AdbidCommonRewardVideoAdapter>)adapter;

- (void)rewardVideo_didAdStartPlayWithAdapter:(id<AdbidCommonRewardVideoAdapter>)adapter;

- (void)rewardVideo_didAdPlayFinishWithAdapter:(id<AdbidCommonRewardVideoAdapter>)adapter error:(nullable NSError *)error;

- (void)rewardVideo_didAdVerifyRewardWithAdapter:(id<AdbidCommonRewardVideoAdapter>)adapter;

/// 广告完成转化（用户关闭落地页）。interactionType 为公共落地页类型。
/// 与关闭不同：关闭是激励视频播放结束，转化是落地页交互结束，两者时序不固定，
/// 转化可能在关闭之后才回调。
- (void)rewardVideo_didFinishConversionWithAdapter:(id<AdbidCommonRewardVideoAdapter>)adapter
                                   interactionType:(AdbidAdRedirectionType)interactionType;

@optional
/// 兼容旧适配器：不带素材的加载成功回调。
- (void)rewardVideo_didLoadAdWithAdapter:(id<AdbidCommonRewardVideoAdapter>)adapter price:(NSInteger)price
    __attribute__((deprecated("请使用 rewardVideo_didLoadAdWithAdapter:price:material:")));

@end

NS_ASSUME_NONNULL_END
