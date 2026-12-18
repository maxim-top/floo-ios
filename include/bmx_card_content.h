//-------------------------------------------------------------------------------------------------
// Card message content model and JSON codec.
//-------------------------------------------------------------------------------------------------

#ifndef bmx_card_content_h
#define bmx_card_content_h

#include <memory>
#include <atomic>
#include <mutex>
#include <cstdint>
#include <string>
#include <vector>

#include "bmx_base_object.h"
#include "bmx_error.h"

namespace floo {

class BMXCardMessageCodec;

class EXPORT_API BMXCardContentItem : public BMXBaseObject {
public:
  enum class Type {
    Text = 0,
    Image,
    Voice,
    Video,
    File,
  };

  enum class TransferStatus {
    NotStart = 0,
    Transferring,
    Success,
    Failed,
    Canceled,
  };

  static std::shared_ptr<BMXCardContentItem> createText(const std::string& itemId,
                                                        const std::string& text);
  static std::shared_ptr<BMXCardContentItem> createImage(const std::string& itemId,
                                                         const std::string& localPath,
                                                         const std::string& displayName,
                                                         const std::string& mimeType,
                                                         double width,
                                                         double height);
  static std::shared_ptr<BMXCardContentItem> createVoice(const std::string& itemId,
                                                         const std::string& localPath,
                                                         const std::string& displayName,
                                                         const std::string& mimeType,
                                                         int duration);
  static std::shared_ptr<BMXCardContentItem> createVideo(const std::string& itemId,
                                                         const std::string& localPath,
                                                         const std::string& displayName,
                                                         const std::string& mimeType,
                                                         int duration,
                                                         double width,
                                                         double height,
                                                         const std::string& thumbnailPath = "");
  static std::shared_ptr<BMXCardContentItem> createFile(const std::string& itemId,
                                                        const std::string& localPath,
                                                        const std::string& displayName,
                                                        const std::string& mimeType);
  static std::string thumbnailCachePathForVideoPath(const std::string& videoPath);

  const std::string& itemId() const;
  Type type() const;
  const std::string& text() const;
  const std::string& localPath() const;
  const std::string& remoteUrl() const;
  const std::string& displayName() const;
  const std::string& mimeType() const;
  const std::string& sha256() const;
  int64_t fileLength() const;
  int duration() const;
  double width() const;
  double height() const;
  const std::string& thumbnailPath() const;
  const std::string& thumbnailUrl() const;
  TransferStatus transferStatus() const;
  bool isFileItem() const;
  bool usesPlaceholder() const;
  // A detached snapshot for UI/JNI readers while transfer fields are changing.
  std::shared_ptr<BMXCardContentItem> snapshotForCard() const;

  // Used by the SDK transfer coordinator after upload/download finishes.
  void setRemoteUrlForCard(const std::string& remoteUrl);
  void setThumbnailUrlForCard(const std::string& thumbnailUrl);
  void setLocalPathForCard(const std::string& localPath);
  void setThumbnailPathForCard(const std::string& thumbnailPath);
  void setTransferStatusForCard(TransferStatus status);

private:
  explicit BMXCardContentItem(Type type);

  Type mType;
  std::atomic<TransferStatus> mTransferStatus;
  mutable std::mutex mTransferMutex;
  std::string mItemId;
  std::string mText;
  std::string mLocalPath;
  std::string mRemoteUrl;
  std::string mDisplayName;
  std::string mMimeType;
  std::string mSha256;
  int64_t mFileLength;
  int mDuration;
  double mWidth;
  double mHeight;
  std::string mThumbnailPath;
  std::string mThumbnailUrl;

  friend class BMXCardMessageCodec;
};

typedef std::shared_ptr<BMXCardContentItem> BMXCardContentItemPtr;
typedef std::vector<BMXCardContentItemPtr> BMXCardContentItemList;

class EXPORT_API BMXCardMessageCodec {
public:
  static const std::string& extensionKey();
  static const std::string& fallbackContent();
  static BMXErrorCode validate(const BMXCardContentItemList& items, bool requireRemoteUrl);
  static BMXErrorCode encode(const BMXCardContentItemList& items, JSON& extension);
  static BMXErrorCode decode(const JSON& extension, BMXCardContentItemList& items);
};

}

#endif /* bmx_card_content_h */
