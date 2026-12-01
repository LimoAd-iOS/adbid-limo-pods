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
NS_ASSUME_NONNULL_BEGIN

@class AdbidNativeAd;

@protocol AdbidNativeAdDelegate <NSObject>
/// 广告加载成功
- (void)nativeAdDidLoad:(AdbidNativeAd *)nativeAd;
/// 广告加载失败
- (void)nativeAd:(AdbidNativeAd *)nativeAd didFailToLoadWithError:(NSError *)error;

@optional

/**
 当自渲染广告被点击时调用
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

/**
 模版卡片关闭。仅 isExpressAd 为 YES 时会触发。
 关闭被转成点击时不回调，广告继续留在页面上。
 宿主收到回调后自行把卡片从列表移除。
 */
- (void)nativeAdViewWillClose:(AdbidNativeAd *)nativeAd;

@end

@interface AdbidNativeAd : NSObject

/**
 广告素材
 */
@property (atomic, strong, readonly, nullable) AdbidNativeObj *data;

/// 广告对象，在nativeAdViewDidClick回调后有值
@property (nonatomic, weak) id<AdbidNativeAdDelegate> delegate;
/**
 必传.
 处理广告点击事件的根视图控制器。
 */
@property (nonatomic, weak, readwrite) UIViewController *rootViewController;

/// 客户显式设置时覆盖渠道云端/SDK默认值；不设置则保留渠道默认值。
@property (nonatomic, assign) BOOL shouldMuted;

@property (nonatomic, assign, readonly) NSInteger eCPM;

// 广告信息
@property (nonatomic, readonly) AdbidAdInfoModel* adInfo;

- (instancetype)initWithSlotId:(NSString *)slotId;

/**
 只出模版的广告位在 loadAd 之前调用。
 领摩渠道创建 LeadMoadNativeTemplateAd。不是 4011–4015 的填充按失败进入瀑布流下一家。
 混出和只出自渲染不要调用。
 */
- (void)requireServerTemplate;

/**
 * 加载信息流广告
 */
- (void)loadAd;
/**
 * 通过Token加载信息流广告
 */
- (void)loadAdWithToken:(NSString *)token;
 
/// 已在主线程则直接注册展示；非主线程会切到主线程再注册。
- (void)registerContainer:(__kindof UIView *)containerView
            mainImageView:(__kindof UIImageView *)mainImageView
       withClickableViews:(NSArray<__kindof UIView *> *_Nullable)clickableViews
              extraConfig:(nullable NSDictionary *)extraConfig;

/**
 注册点击事件。已在主线程则直接注册展示；非主线程会切到主线程再注册。
 @param containerView 原生广告的容器视图。必传
 @param mainImageView 原生广告的大图容器
 @param clickableViews 可点击的视图数组。可选
 */
- (void)registerContainer:(__kindof UIView *)containerView mainImageView:(__kindof UIImageView *) mainImageView
       withClickableViews:(NSArray<__kindof UIView *> *_Nullable)clickableViews;
/// price 二价（即竞败方最高价）
- (void)winNotice:(NSInteger)price;
/// info 竞胜方平台  竞胜方最高价
- (void)lossNotice:(AdbidBidLossInfo *)info;
///是否准备好，准备好了才能加载广告
- (BOOL)isReady;

/**
 混出时，isExpressAd 为 YES 才返回 4011–4015 模版卡片。
 高度已按宽度算好。点击、曝光和关闭都绑在这张视图上，不要再 registerContainer。
 自渲染填充返回 nil。
 */
- (nullable UIView *)templateViewWithWidth:(CGFloat)width;

@end

NS_ASSUME_NONNULL_END
