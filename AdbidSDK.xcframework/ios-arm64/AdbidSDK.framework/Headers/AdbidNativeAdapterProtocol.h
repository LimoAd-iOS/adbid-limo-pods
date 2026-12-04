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

/// 开屏广告适配层代理（回调给AdbidNativeAd）
@protocol AdbidNativeAdapterDelegate <NSObject>
@optional
/// 素材加载成功
/// data 素材
/// resource 本地素材
- (void)adapterDidLoadNativeAd:(id)adapter data:(NSDictionary*)data  localResource:(NSDictionary*)resource;
/// 素材加载成功，并携带平台扩展数据
- (void)adapterDidLoadNativeAd:(id)adapter
                          data:(NSDictionary *)data
                 localResource:(NSDictionary *)resource
                         extra:(NSDictionary *)extra;
/// 加载失败
- (void)adapter:(id)adapter didFailToLoadNativeAdWithError:(NSError *)error;
/// 展示成功
- (void)adapterDidShowNativeAd:(id)adapter;
/// 展示失败
- (void)adapter:(id)adapter didFailToShowNativeAdWithError:(NSError *)error;
/// 广告点击
- (void)adapterDidClickNativeAd:(id)adapter;
/// 广告关闭
- (void)adapterDidCloseNativeAd:(id)adapter;
/// 领摩 4011–4015 模版卡片真正关闭。关闭转点击时不会走到这里。
- (void)adapterNativeAdViewWillClose:(id)adapter;

@end

/// 开屏广告适配层抽象协议
@protocol AdbidNativeAdapterProtocol <NSObject>

/// 广告位ID（不同广告商的ID，如穿山甲的slotID、广点通的placementID）
@property (nonatomic, copy, readonly) NSString *slotId;

/// 初始化方法
- (instancetype)initWithSlotId:(NSString *)slotId;

/// 加载广告
- (void)loadAd;

/// 竞胜上报
- (void)winNotice:(NSInteger)price;

/// 竞败上报
- (void)lossNotice:(AdbidBidLossInfo *)info;
/*
 * containerView 广告主视图(容器)
 * mainImageView 广告图
 * clickableViews 可点击view的数组
*/
- (void)registerContainer:(__kindof UIView *)containerView mainImageView:(__kindof UIImageView *) mainImageView
       withClickableViews:(NSArray<__kindof UIView *> *_Nullable)clickableViews;

@optional
/// 通过 bidding token 加载。旧版 adapter 可不实现，聚合层会回落到 loadAd。
- (void)loadAdWithToken:(NSString *)token;
/*
 * 带额外配置的注册方法。已知 extraConfig key：
 *   - mediaView  AdbidNativeMediaView*  页面持有的媒体视图。视频广告时，adapter 可把渠道播放视图嵌进它。
 */
- (void)registerContainer:(__kindof UIView *)containerView
            mainImageView:(__kindof UIImageView *)mainImageView
       withClickableViews:(NSArray<__kindof UIView *> *)clickableViews
              extraConfig:(NSDictionary *)extraConfig;
//是否可以显示
- (BOOL)isReady;
/// 4011–4015 模版卡片。其他填充返回 nil。
- (nullable UIView *)templateViewWithWidth:(CGFloat)width;

@end

NS_ASSUME_NONNULL_END
