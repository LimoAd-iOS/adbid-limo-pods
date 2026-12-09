//
//  AdbidBaseBannerAdapter.h
//  AdbidSDK
//
//  Created by chaizhiyong on 2026/1/21.
//

#import <Foundation/Foundation.h>
#import <AdbidSDK/AdbidBannerAdapterProtocol.h>
NS_ASSUME_NONNULL_BEGIN

@interface AdbidBaseBannerAdapter : NSObject<AdbidBannerAdapterProtocol>

@property (nonatomic, assign) BOOL showCloseButton;
@property (nonatomic, assign) NSInteger autoRefreshInterval;
@property (nonatomic, assign) CGSize adSize;
@property (nonatomic, copy, readonly) NSString *slotId;
@property (nonatomic, strong, readonly, nullable) UIView *bannerView;

/// 唯一构造入口：必须带 slotId。
- (instancetype)initWithSlotId:(NSString *)slotId NS_DESIGNATED_INITIALIZER;

@end

NS_ASSUME_NONNULL_END
