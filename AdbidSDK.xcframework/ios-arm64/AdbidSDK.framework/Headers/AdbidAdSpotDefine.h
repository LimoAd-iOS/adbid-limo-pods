//
//  AdbidAdSpotDefine.h
//  AdbidSDK
//

#import <UIKit/UIKit.h>
#import <AdbidSDK/AdbidAdInfoModel.h>

NS_ASSUME_NONNULL_BEGIN

@protocol AdbidAdSpotDefine <NSObject>

/// 聚合广告位 Id
@property (nonatomic, copy) NSString *adspotid;

- (instancetype)initWithAdspotId:(NSString *)adspotid
                           extra:(nullable NSDictionary *)extra;

- (void)loadAdPolicy;

- (nullable AdbidAdInfoModel *)getAdInfo;

- (void)destroyAdapters;

- (void)performAdapterLoadResultOnMainThread:(void (^)(void))block;

@end

NS_ASSUME_NONNULL_END
