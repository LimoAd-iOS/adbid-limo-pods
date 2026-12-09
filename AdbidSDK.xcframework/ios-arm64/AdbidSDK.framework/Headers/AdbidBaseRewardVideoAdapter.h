//
//  AdbidBaseRewardVideoAdapter.h
//  AdbidSDK
//
//  Created by chaizhiyong on 2026/1/21.
//

#import <Foundation/Foundation.h>
#import <AdbidSDK/AdbidRewardVideoAdapterProtocol.h>

NS_ASSUME_NONNULL_BEGIN
@interface AdbidBaseRewardVideoAdapter : NSObject<AdbidRewardVideoAdapterProtocol>

@property (nonatomic, copy, readonly) NSString *slotId;

/// 唯一构造入口：必须带 slotId。
- (instancetype)initWithSlotId:(NSString *)slotId NS_DESIGNATED_INITIALIZER;

@end

NS_ASSUME_NONNULL_END
