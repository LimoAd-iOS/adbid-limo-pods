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

/// 横幅广告适配层抽象协议
@protocol AdbidBannerAdapterProtocol <NSObject>

@property (nonatomic, assign) BOOL showCloseButton;
@property (nonatomic, assign) NSInteger autoRefreshInterval;
@property (nonatomic, assign) CGSize adSize;
/// 广告位ID（不同广告商的ID，如穿山甲的slotID、广点通的placementID）
@property (nonatomic, copy, readonly) NSString *slotId;

- (instancetype)initWithSlotId:(NSString *)slotId;

/// 展示广告到宿主容器（主线程调用，容器高度 50pt）。成功返回 YES。
- (BOOL)showBannerAdWithView:(UIView *)view;
/// 渠道 Banner 视图。LM 等渠道是 UIView，宿主可自行添加到页面。
@property (nonatomic, strong, readonly, nullable) UIView *bannerView;

/// 移除广告视图
- (void)removeInterstitialView;

@end

NS_ASSUME_NONNULL_END
