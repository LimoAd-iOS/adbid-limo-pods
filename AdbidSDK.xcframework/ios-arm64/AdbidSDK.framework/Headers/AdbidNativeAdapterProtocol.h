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
/// 领摩模版卡片真正关闭。关闭转点击时不会走到这里。
- (void)adapterNativeAdViewWillClose:(id)adapter;

@end

/// 开屏广告适配层抽象协议
@protocol AdbidNativeAdapterProtocol <NSObject>

/// 广告位ID（不同广告商的ID，如穿山甲的slotID、广点通的placementID）
@property (nonatomic, copy, readonly) NSString *slotId;

/// 初始化方法
- (instancetype)initWithSlotId:(NSString *)slotId;
/*
 * containerView 广告主视图(容器)
 * mainImageView 广告图
 * clickableViews 可点击view的数组
 */
- (void)registerContainer:(__kindof UIView *)containerView mainImageView:(__kindof UIImageView *) mainImageView
       withClickableViews:(NSArray<__kindof UIView *> *_Nullable)clickableViews;

@end

NS_ASSUME_NONNULL_END
