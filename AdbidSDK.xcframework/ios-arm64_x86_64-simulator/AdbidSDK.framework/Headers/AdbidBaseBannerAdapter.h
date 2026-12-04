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
@property (nonatomic, copy, readonly) NSString* currentRequestId;
@property (nonatomic, strong, readonly, nullable) UIView *bannerView;
- (instancetype)initWithSlotId:(NSString *)slotId requestId:(NSString*)requestId NS_DESIGNATED_INITIALIZER;
- (void)updateCurrentRequestId:(NSString *)requestId;
- (instancetype)init NS_UNAVAILABLE;

//是否可以显示
- (BOOL)isReady;

@end

NS_ASSUME_NONNULL_END
