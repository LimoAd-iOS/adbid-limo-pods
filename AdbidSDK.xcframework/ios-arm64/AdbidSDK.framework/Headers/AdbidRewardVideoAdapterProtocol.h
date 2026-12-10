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
@protocol AdbidRewardVideoAdapterProtocol <NSObject>

/// 广告位ID（不同广告商的ID，如穿山甲的slotID、广点通的placementID）
@property (nonatomic, copy, readonly) NSString *slotId;

/// 初始化方法
- (instancetype)initWithSlotId:(NSString *)slotId;

/// 展示广告（主线程调用）
- (void)showAd:(UIViewController *)viewController;

@end

NS_ASSUME_NONNULL_END
