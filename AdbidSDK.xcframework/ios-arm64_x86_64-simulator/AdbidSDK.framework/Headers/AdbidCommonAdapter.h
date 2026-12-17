//
//  AdbidCommonAdapter.h
//  AdbidSDK
//
//  渠道适配器的公共加载协议。开屏配置键和 Adbid 使用同一套字符串。
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidPublicDefine.h>

NS_ASSUME_NONNULL_BEGIN

static NSString * const kAdbidAdPresentControllerKey = @"AdbidAdPresentController";
static NSString * const kAdbidAdLoadTimeoutKey = @"AdbidAdLoadTimeout";
static NSString * const kAdbidSupplierMediaIdKey = @"AdbidSupplierMediaId";
static NSString * const kAdbidAdVideoMutedKey = @"AdbidAdVideoMuted";
static NSString * const kAdbidAdSizeKey = @"AdbidAdSize";
static NSString * const kAdbidSplashBottomViewKey = @"AdbidSplashBottomView";
static NSString * const kAdbidAdTokenKey = @"AdbidAdToken";                                    // NSString，竞价 token
static NSString * const kAdbidAdAllowPersonalizedKey = @"AdbidAdAllowPersonalized";             // NSNumber(BOOL)，是否允许个性化广告

/// MARK: - 适配器 config 数据模版用到的键
/// 所有渠道适配器的 adapter_loadAdWithPlacementId:config: 都按这套键传值；
/// 没传的键保持适配器自身默认值，不会覆盖。
static NSString * const kAdbidAdapterConfigVersionKey      = @"AdbidAdapterConfigVersion";      // NSNumber，模版版本
static NSString * const kAdbidNativeAdapterTypeKey         = @"AdbidNativeAdapterType";         // NSNumber(AdbidNativeAdType)
static NSString * const kAdbidNativeAdapterRequestIdKey    = @"AdbidNativeAdapterRequestId";    // NSString
static NSString * const kAdbidNativeAdapterPositionIdKey   = @"AdbidNativeAdapterPositionId";   // NSString
static NSString * const kAdbidNativeAdapterExtKey          = @"AdbidNativeAdapterExt";          // NSDictionary，渠道自定义参数
static NSString * const kAdbidAdapterConfigExtraKey        = @"AdbidAdapterExtra";             // NSDictionary，宿主扩展参数。适配器从 config 读取，不再经 registerContainer 传参

typedef NS_ENUM(NSInteger, AdbidBidWinLossResultType) {
    AdbidBidWinLossResultTypeWin = 0,
    AdbidBidWinLossResultTypeLoss = 1
};

@interface AdbidBidWinLossResult : NSObject

@property (nonatomic, assign) AdbidBidWinLossResultType bidResultType;
/// 竞败：胜方价格；竞胜：本次竞胜价，仅作参考。
@property (nonatomic, assign) NSInteger winPrice;
/// 竞胜：结算用的二价，渠道竞胜上报取这个值。
@property (nonatomic, assign) NSInteger secondPrice;
/// 竞败：胜方所属平台。竞胜时无意义。
@property (nonatomic, assign) AdbidPlatform winnerPlatform;

- (instancetype)initWithBidResultType:(AdbidBidWinLossResultType)bidResultType
                             winPrice:(NSInteger)winPrice
                          secondPrice:(NSInteger)secondPrice;

@end

/**
 适配器 config 的数据模版。

 config 是聚合层 / 宿主传给渠道适配器的唯一载体，键和类型固定，取值请用下面的访问器，
 避免各适配器各写一套类型判断。没有传的键不会被应用，适配器保持自身默认值。

 用法：

     NSMutableDictionary *config = [AdbidAdapterConfigTemplate template];
     config[kAdbidAdPresentControllerKey] = self;
     config[kAdbidAdSizeKey] = [NSValue valueWithCGSize:CGSizeMake(375, 0)];
     config[kAdbidNativeAdapterTypeKey] = @(AdbidNativeAdTypeTemplate);
     [adapter adapter_loadAdWithPlacementId:placementId config:config];
 */
@interface AdbidAdapterConfigTemplate : NSObject

/// 当前模版版本，随键增减递增。
@property (class, nonatomic, readonly) NSInteger version;

/// 全量模版：所有键都在，值是可用的默认值（controller 用 NSNull 占位，必须由调用方填真实控制器）。
+ (NSMutableDictionary *)template;

/// 常用字段一次填好；不关心信息流类型时用这个。
+ (NSMutableDictionary *)templateWithController:(nullable UIViewController *)controller
                                           size:(CGSize)size
                                          muted:(BOOL)muted
                                        timeout:(NSInteger)timeout;

/// 信息流场景用这个，额外指定自渲染 / 模版。
+ (NSMutableDictionary *)templateWithController:(nullable UIViewController *)controller
                                           size:(CGSize)size
                                          muted:(BOOL)muted
                                        timeout:(NSInteger)timeout
                                   nativeAdType:(AdbidNativeAdType)nativeAdType;

/// 取值：类型不对或没传时返回 nil / 默认值，调用方不需要再写 isKindOfClass 判断。
+ (nullable UIViewController *)controllerInConfig:(nullable NSDictionary *)config;
+ (CGSize)sizeInConfig:(nullable NSDictionary *)config;
+ (NSInteger)timeoutInConfig:(nullable NSDictionary *)config;
+ (BOOL)hasMutedInConfig:(nullable NSDictionary *)config;
+ (BOOL)mutedInConfig:(nullable NSDictionary *)config;
/// 是否允许个性化广告（kAdbidAdAllowPersonalizedKey）。没传或类型不对时返回 NO。
+ (BOOL)allowPersonalizedInConfig:(nullable NSDictionary *)config;
+ (BOOL)hasNativeAdTypeInConfig:(nullable NSDictionary *)config;
+ (AdbidNativeAdType)nativeAdTypeInConfig:(nullable NSDictionary *)config;
+ (nullable NSString *)stringForKey:(NSString *)key inConfig:(nullable NSDictionary *)config;

/// 竞价 token（kAdbidAdTokenKey）。没传或类型不对返回 nil，适配器据此决定走 token 加载还是普通加载。
+ (nullable NSString *)tokenInConfig:(nullable NSDictionary *)config;

/// 宿主扩展参数（kAdbidAdapterConfigExtraKey）。没传、类型不对或空字典返回 nil。
/// 适配器在 adapter_loadAdWithPlacementId:config: 里读一次即可，展示阶段不用再收参数。
+ (nullable NSDictionary *)extraInConfig:(nullable NSDictionary *)config;
+ (nullable NSDictionary *)dictionaryForKey:(NSString *)key inConfig:(nullable NSDictionary *)config;

/// 通用取值：过滤 NSNull / 空字典，返回原值，类型由调用方判断。
/// 用于类型专属的键，例如开屏的 kAdbidSplashBottomViewKey。
+ (nullable id)objectForKey:(NSString *)key inConfig:(nullable NSDictionary *)config;

@end

@protocol AdbidCommonAdapter <NSObject>
@required

/// 唯一的加载入口。聚合层只会通过它驱动适配器发起请求，不会去调 loadAd。
/// 聚合保证在加载队列调用，适配器不需要自己切线程。
/// @param placementId 渠道广告位。可能和创建适配器时的 slotId 不同，需要时按它重建渠道对象。
/// @param config      按 AdbidAdapterConfigTemplate 组装的数据模版，含尺寸、超时、底部视图、
///                    落地页控制器、静音、竞价 token；没传的键保持适配器默认值。
- (void)adapter_loadAdWithPlacementId:(NSString *)placementId
                               config:(NSDictionary *)config;

@optional

/// 广告是否可展示。聚合在展示前调用。
/// 适配器在这里询问渠道对象能否展示。
- (BOOL)adapter_isAdValid;

/// 竞价结果回调。竞价的唯一入口，聚合只调这一个方法，不再直接调 winNotice: / lossNotice:。
/// win 带二价，loss 带胜方价格与平台。适配器在这里拆包，内部转给各自的 winNotice: / lossNotice:；
/// 基类不实现本方法，没实现的适配器聚合会回落到直调 winNotice: / lossNotice:。
- (void)adapter_sendNotificationWithBidResult:(AdbidBidWinLossResult *)result;

@end

NS_ASSUME_NONNULL_END
