//
//  LMNativeAd.h
//  LeadmoadAdSDK
//
//  Created by youzhadoubao on 2025/9/25.
//

#import <Foundation/Foundation.h>
#import <AdbidSDK/AdbidNativeObj.h>
#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidBidLossInfo.h>
#import <AdbidSDK/AdbidAdInfoModel.h>
#import <AdbidSDK/AdbidBaseAdSpot.h>
#import <AdbidSDK/AdbidPublicDefine.h>
NS_ASSUME_NONNULL_BEGIN

@class AdbidNativeAd;
@class AdbidNativeMediaView;

@protocol AdbidNativeAdDelegate <NSObject>
/// 广告加载成功。data.isExpressAd 为 YES 时展示 data.expressView；为 NO 时自行排版并 registerContainer。
- (void)nativeAdDidLoad:(AdbidNativeAd *)nativeAd;
/// 广告加载失败。模版渲染失败也走这里。
- (void)nativeAd:(AdbidNativeAd *)nativeAd didFailToLoadWithError:(NSError *)error;

@optional

/**
 当广告被点击时调用
 */
- (void)nativeAdViewDidClick:(AdbidNativeAd *)nativeAd;

/**
 广告曝光回调
 */
- (void)nativeAdViewDidExpose:(AdbidNativeAd *)nativeAd;

/**
 广告展示失败
 */
- (void)nativeAd:(AdbidNativeAd *)nativeAd didFailToShowWithError:(NSError *)error;

/// 模版关闭。页面需要自行把 data.expressView 从列表里移除。
- (void)nativeAdDidClose:(AdbidNativeAd *)nativeAd;

@end

@interface AdbidNativeAd : AdbidBaseAdSpot

/**
 胜出素材。isExpressAd 为 YES 时使用 expressView；为 NO 时页面自行排版并 registerContainer。
 */
@property (atomic, strong, readonly, nullable) AdbidNativeObj *data;

/// 广告回调
@property (nonatomic, weak) id<AdbidNativeAdDelegate> delegate;
/**
 必传.
 处理广告点击事件的根视图控制器。模版渲染前需要设好。
 */
@property (nonatomic, weak, readwrite) UIViewController *rootViewController;

/// 自渲染：调用方显式设置时覆盖渠道默认，不设置则保留渠道默认。模版：默认静音，并在加载前写给适配器。
@property (nonatomic, assign) BOOL shouldMuted;

/// 模版宽度。高度为 0 时由渠道按内容自适应。需在 loadAd 前设置。自渲染忽略。
@property (nonatomic, assign) CGSize adSize;

/// 信息流类型：自渲染 / 模版。默认自渲染，由外部 App 在 loadAd 前设置，加载时透传给适配层。
/// 模版类型下渠道返回 data.isExpressAd = YES，页面直接使用 data.expressView；自渲染下页面自行排版。
/// loadAd 时会和聚合配置 ad_positions.render_type（1 自渲染 / 2 模版）比对，对不上直接回调错误（-20013）不发起加载；
/// 配置未下发 render_type 时不校验。
@property (nonatomic, assign) AdbidNativeAdType nativeAdType;

/// 宿主扩展参数。需在 loadAd 前设置，加载时随 config 的 extra（kAdbidAdapterConfigExtraKey）下发给适配器，
/// 由适配器自己在 adapter_loadAdWithPlacementId:config: 里读取并保存（聚合不读、不解析内容）。
/// 只对自渲染生效。
@property (nonatomic, copy, nullable) NSDictionary *adapterExtra;

@property (nonatomic, assign, readonly) NSInteger eCPM;

// 广告信息
@property (nonatomic, readonly) AdbidAdInfoModel* adInfo;

/// 创建信息流。自渲染还是模版由胜出渠道的返回决定。
- (instancetype)initWithSlotId:(NSString *)slotId;

/// 本次请求号。
- (nullable NSString *)getRequestId;

/**
 * 加载信息流广告
 */
- (void)loadAd;
/**
 * 通过Token加载信息流广告
 */
- (void)loadAdWithToken:(NSString *)token;

/**
 注册点击事件。已在主线程则直接注册展示；非主线程会切到主线程再注册。
 模版信息流不要调用。
 @param containerView 原生广告的容器视图。必传
 @param mainImageView 原生广告的大图容器
 @param clickableViews 可点击的视图数组。可选
 */
- (void)registerContainer:(__kindof UIView *)containerView mainImageView:(__kindof UIImageView *) mainImageView
       withClickableViews:(NSArray<__kindof UIView *> *_Nullable)clickableViews;

/**
 注册点击事件，媒体壳由宿主显式传入，SDK 不再从容器里查找。
 已在主线程则直接注册展示；非主线程会切到主线程再注册。模版信息流不要调用。
 @param containerView 原生广告的容器视图。必传
 @param mainImageView 原生广告的大图容器。可选(如果广告是图片素材，必须传图片容器)
 @param mediaView 聚合媒体壳 AdbidNativeMediaView，必须是 containerView 本身或其后代。
                  视频广告必传；普通图片不需要渠道媒体组件时可传 nil。
 @param clickableViews 可点击的视图数组。可选
 */
- (void)registerContainer:(__kindof UIView *)containerView
            mainImageView:(__kindof UIImageView *_Nullable)mainImageView
                mediaView:(nullable AdbidNativeMediaView *)mediaView
       withClickableViews:(NSArray<__kindof UIView *> *_Nullable)clickableViews;

/// 解绑四参数注册建立的媒体挂载与渠道注册。三参数旧入口不受影响。
- (void)unregisterContainer;
/// price 二价（即竞败方最高价）
- (void)winNotice:(NSInteger)price;
/// info 竞胜方平台  竞胜方最高价
- (void)lossNotice:(AdbidBidLossInfo *)info;
///是否准备好，准备好了才能加载广告
- (BOOL)isReady;

@end

NS_ASSUME_NONNULL_END
