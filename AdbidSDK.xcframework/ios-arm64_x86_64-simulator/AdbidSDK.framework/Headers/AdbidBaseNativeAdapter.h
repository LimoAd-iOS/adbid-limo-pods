//
//  AdbidBaseSplashAdapter.h
//  AdbidSDK
//
//  Created by chaizhiyong on 2026/1/21.
//

#import <Foundation/Foundation.h>
#import <AdbidSDK/AdbidNativeAdapterProtocol.h>
#import <AdbidSDK/AdbidPublicDefine.h>
NS_ASSUME_NONNULL_BEGIN

@interface AdbidBaseNativeAdapter : NSObject<AdbidNativeAdapterProtocol>
/**
 必传.
 处理广告点击事件的根视图控制器。
 */
@property (nonatomic, copy, readonly) NSString *slotId;
@property (nonatomic, copy, readonly) NSString *currentRequestId;

/// 信息流类型：自渲染 / 模版。默认自渲染，由 AdbidNativeAd 在加载前透传下来。
@property (nonatomic, assign) AdbidNativeAdType nativeAdType;
 
- (instancetype)initWithSlotId:(NSString *)slotId requestId:(NSString*)requestId NS_DESIGNATED_INITIALIZER;
- (void)updateCurrentRequestId:(NSString *)requestId;
- (instancetype)init NS_UNAVAILABLE;

/// 按信息流类型加载广告。loadAd 会转到这个方法，子类按类型实现自己的加载逻辑。
/// 子类未重写时回调“未实现按信息流类型加载”。
- (void)loadAdWithNativeAdType:(AdbidNativeAdType)nativeAdType;

/// 带 extraConfig 的渲染重载，未 override 的子类回落到 3 参版本
- (void)registerContainer:(__kindof UIView *)containerView
            mainImageView:(__kindof UIImageView *)mainImageView
       withClickableViews:(NSArray<__kindof UIView *> *_Nullable)clickableViews
              extraConfig:(nullable NSDictionary *)extraConfig;

//是否可以显示
- (BOOL)isReady;

@end

NS_ASSUME_NONNULL_END
