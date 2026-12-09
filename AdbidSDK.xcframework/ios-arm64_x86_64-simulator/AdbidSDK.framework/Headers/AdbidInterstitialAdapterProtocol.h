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
@protocol AdbidInterstitialAdapterDelegate <NSObject>
@optional
/// 素材加载成功 extra 扩展数据
- (void)adapterDidLoadInterstitialAd:(id)adapter extra:(NSDictionary*)extra;
/// 加载失败
- (void)adapter:(id)adapter didFailToLoadInterstitialAdWithError:(NSError *)error;
/// 展示成功
- (void)adapterDidShowInterstitialAd:(id)adapter;
/// 展示失败
- (void)adapter:(id)adapter didFailToShowInterstitialAdWithError:(NSError *)error;
/// 广告点击
- (void)adapterDidClickInterstitialAd:(id)adapter;
/// 广告关闭
- (void)adapterDidCloseInterstitialAd:(id)adapter;
/// 广告完成转化(关闭落地页)
- (void)adapterDidFinishConversion:(id)adapter interactionType:(int)interactionType;

@end

/// 开屏广告适配层抽象协议
@protocol AdbidInterstitialAdapterProtocol <NSObject>

/// 广告位ID（不同广告商的ID，如穿山甲的slotID、广点通的placementID）
@property (nonatomic, copy, readonly) NSString *slotId;

- (instancetype)initWithSlotId:(NSString *)slotId;

/// 展示广告（主线程调用）
- (void)showAd:(UIViewController *)viewController;

@end

NS_ASSUME_NONNULL_END
