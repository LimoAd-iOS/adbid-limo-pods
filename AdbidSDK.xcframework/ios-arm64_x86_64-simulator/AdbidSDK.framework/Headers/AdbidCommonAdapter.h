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

/// MARK: - 适配器 config 数据模版用到的键
/// 所有渠道适配器的 adapter_loadAdWithPlacementId:config: 都按这套键传值；
/// 没传的键保持适配器自身默认值，不会覆盖。
static NSString * const kAdbidAdapterConfigVersionKey      = @"AdbidAdapterConfigVersion";      // NSNumber，模版版本
static NSString * const kAdbidNativeAdapterTypeKey         = @"AdbidNativeAdapterType";         // NSNumber(AdbidNativeAdType)
static NSString * const kAdbidNativeAdapterRequestIdKey    = @"AdbidNativeAdapterRequestId";    // NSString
static NSString * const kAdbidNativeAdapterPositionIdKey   = @"AdbidNativeAdapterPositionId";   // NSString
static NSString * const kAdbidNativeAdapterExtKey          = @"AdbidNativeAdapterExt";          // NSDictionary，渠道自定义参数

typedef NS_ENUM(NSInteger, AdbidBidWinLossResultType) {
    AdbidBidWinLossResultTypeWin = 0,
    AdbidBidWinLossResultTypeLoss = 1
};

@interface AdbidBidWinLossResult : NSObject

@property (nonatomic, assign) AdbidBidWinLossResultType bidResultType;
@property (nonatomic, assign) NSInteger winPrice;
@property (nonatomic, assign) NSInteger secondPrice;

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
+ (BOOL)hasNativeAdTypeInConfig:(nullable NSDictionary *)config;
+ (AdbidNativeAdType)nativeAdTypeInConfig:(nullable NSDictionary *)config;
+ (nullable NSString *)stringForKey:(NSString *)key inConfig:(nullable NSDictionary *)config;

/// 竞价 token（kAdbidAdTokenKey）。没传或类型不对返回 nil，适配器据此决定走 loadAdWithToken: 还是 loadAd。
+ (nullable NSString *)tokenInConfig:(nullable NSDictionary *)config;
+ (nullable NSDictionary *)dictionaryForKey:(NSString *)key inConfig:(nullable NSDictionary *)config;

/// 通用取值：过滤 NSNull / 空字典，返回原值，类型由调用方判断。
/// 用于类型专属的键，例如开屏的 kAdbidSplashBottomViewKey。
+ (nullable id)objectForKey:(NSString *)key inConfig:(nullable NSDictionary *)config;

@end

@protocol AdbidCommonAdapter <NSObject>
@required

/// placementId 是渠道广告位。config 携带超时、底部视图、落地页控制器。
- (void)adapter_loadAdWithPlacementId:(NSString *)placementId
                               config:(NSDictionary *)config;

@optional

- (BOOL)adapter_isAdValid;

- (void)adapter_sendNotificationWithBidResult:(AdbidBidWinLossResult *)result;

@end

NS_ASSUME_NONNULL_END
