//
//  Header.h
//  AdbidSDK
//
//  Created by chaizhiyong on 2026/1/21.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidBidLossInfo.h>

NS_ASSUME_NONNULL_BEGIN

/// 开屏广告适配层代理（回调给AdbidSplashAd）
@protocol AdbidBannerAdapterDelegate <NSObject>
@optional
/// 素材加载成功 extra 扩展数据
- (void)adapterDidLoadBannerAd:(id)adapter extra:(NSDictionary*)extra;
/// 加载失败
- (void)adapterDidFailToLoadBannerAd:(id)adapter withError:(NSError *)error;
/// 展示成功
- (void)adapterDidShowBannerAd:(id)adapter;
/// 展示失败
- (void)adapterDidFailToShowBannerAd:(id)adapter withError:(NSError *)error;
/// 广告点击
- (void)adapterDidClickBannerAd:(id)adapter;
/// 广告关闭
- (void)adapterDidCloseBannerAd:(id)adapter;
/// 广告完成转化(关闭落地页)
- (void)adapterDidFinishConversion:(id)adapter interactionType:(int)interactionType;
/// 自动刷新即将开始
- (void)adapterBannerAdWillRefresh:(id)adapter;

@end

/// 开屏广告适配层抽象协议
@protocol AdbidBannerAdapterProtocol <NSObject>

@property (nonatomic, assign) BOOL showCloseButton;
@property (nonatomic, assign) NSInteger autoRefreshInterval;
@property (nonatomic, assign) CGSize adSize;
/// 广告位ID（不同广告商的ID，如穿山甲的slotID、广点通的placementID）
@property (nonatomic, copy, readonly) NSString *slotId;
@property (nonatomic, copy, readonly) NSString* currentRequestId;

- (instancetype)initWithSlotId:(NSString *)slotId requestId:(NSString*)requestId;
/// 加载广告
- (void)loadAd;

/// 展示广告到宿主容器（主线程调用，容器高度 50pt）。成功返回 YES。
- (BOOL)showBannerAdWithView:(UIView *)view;
/// 渠道 Banner 视图。LM 等渠道是 UIView，宿主可自行添加到页面。
@property (nonatomic, strong, readonly, nullable) UIView *bannerView;

/// 移除广告视图
- (void)removeInterstitialView;

/// 竞胜上报
- (void)winNotice:(NSInteger)price;

/// 竞败上报
- (void)lossNotice:(AdbidBidLossInfo *)info;

@optional
/// 通过 bidding token 加载。旧版 adapter 可不实现，聚合层会回落到 loadAd。
- (void)loadAdWithToken:(NSString *)token;

///是否准备好，准备好了才能加载广告
- (BOOL)isReady;
@end

NS_ASSUME_NONNULL_END
