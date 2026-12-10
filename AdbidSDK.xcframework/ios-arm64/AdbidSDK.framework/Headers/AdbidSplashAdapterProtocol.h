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
/// 开屏广告适配层抽象协议
@protocol AdbidSplashAdapterProtocol <NSObject>

@property (nonatomic, copy, readonly) NSString *slotId;

/// 初始化方法
- (instancetype)initWithSlotId:(NSString *)slotId;

/// 展示广告（主线程调用）。
/// 已废弃：聚合只调用 adapter_showAdInWindow:（见 AdbidCommonSplashAdapter）。
/// 仅老适配器兼容用，新适配器不要再实现这三个方法。
@optional
- (void)showAd:(UIViewController *)viewController;

- (void)showAdToWindow:(UIWindow *)window;

- (void)showAdToWindow:(UIWindow *)window bottomView:(nullable UIView *)bottomView;

@end

NS_ASSUME_NONNULL_END
