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

/// 唯一构造入口：必须带 slotId。
- (instancetype)initWithSlotId:(NSString *)slotId NS_DESIGNATED_INITIALIZER;

/// 自渲染注册容器。基类只提供空实现兜底（打日志，不注册），
/// 自渲染渠道必须重写，把容器/主图/可点视图交给渠道 SDK，否则曝光与点击都不会回传。
/// 渠道媒体视图由基类统一挂进聚合媒体壳（见 adnMediaView），这里不需要再查找或挂载。
- (void)registerContainer:(__kindof UIView *)containerView
            mainImageView:(__kindof UIImageView *)mainImageView
       withClickableViews:(NSArray<__kindof UIView *> *_Nullable)clickableViews;

#pragma mark - 渠道媒体视图

/// 渠道自己的媒体视图。基类负责把它挂进聚合的媒体壳，渠道不需要 addSubview、也不接触壳内部。
/// 普通图片不需要渠道组件时返回 nil；同一次绑定期间必须返回同一实例。
/// 默认 nil。
- (nullable UIView *)adnMediaView;

@end

NS_ASSUME_NONNULL_END
