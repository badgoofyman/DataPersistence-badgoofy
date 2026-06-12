#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <filesystem>
#include "../repository/IRepository.h"
#include "../repository/JsonRepository.h"
#include "../model/Sample.h"
#include "../model/Order.h"

using ::testing::Return;
using ::testing::ElementsAre;

// ── Mock ────────────────────────────────────────────────────────────────────

class MockSampleRepository : public IRepository<Sample> {
public:
    MOCK_METHOD(std::vector<Sample>, findAll, (), (const, override));
    MOCK_METHOD(std::optional<Sample>, findById, (const std::string&), (const, override));
    MOCK_METHOD(void, save, (const Sample&), (override));
    MOCK_METHOD(void, update, (const Sample&), (override));
    MOCK_METHOD(void, remove, (const std::string&), (override));
};

// ── Mock 기반 인터페이스 테스트 ──────────────────────────────────────────────

TEST(MockRepositoryTest, FindAllReturnsExpectedSamples) {
    MockSampleRepository repo;
    Sample s1{"S-001", "실리콘 웨이퍼-8인치", 30.0, 0.92, 100};
    Sample s2{"S-002", "GaAs 웨이퍼-4인치",   45.0, 0.85,  50};

    EXPECT_CALL(repo, findAll()).WillOnce(Return(std::vector<Sample>{s1, s2}));

    auto results = repo.findAll();
    ASSERT_EQ(results.size(), 2u);
    EXPECT_EQ(results[0].id, "S-001");
    EXPECT_EQ(results[1].id, "S-002");
}

TEST(MockRepositoryTest, FindByIdReturnsCorrectSample) {
    MockSampleRepository repo;
    Sample s{"S-001", "실리콘 웨이퍼-8인치", 30.0, 0.92, 100};

    EXPECT_CALL(repo, findById("S-001")).WillOnce(Return(std::optional<Sample>{s}));
    EXPECT_CALL(repo, findById("S-999")).WillOnce(Return(std::nullopt));

    auto found = repo.findById("S-001");
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name, "실리콘 웨이퍼-8인치");

    EXPECT_FALSE(repo.findById("S-999").has_value());
}

TEST(MockRepositoryTest, SaveCallsRepository) {
    MockSampleRepository repo;
    Sample s{"S-001", "실리콘 웨이퍼-8인치", 30.0, 0.92, 100};

    EXPECT_CALL(repo, save(s)).Times(1);
    repo.save(s);
}

TEST(MockRepositoryTest, UpdateCallsRepository) {
    MockSampleRepository repo;
    Sample s{"S-001", "실리콘 웨이퍼-8인치", 30.0, 0.92, 200};

    EXPECT_CALL(repo, update(s)).Times(1);
    repo.update(s);
}

TEST(MockRepositoryTest, RemoveCallsRepository) {
    MockSampleRepository repo;

    EXPECT_CALL(repo, remove("S-001")).Times(1);
    repo.remove("S-001");
}

// ── JsonRepository 파일 I/O 테스트 ──────────────────────────────────────────

class JsonSampleRepositoryTest : public ::testing::Test {
protected:
    std::string file_{"temp_samples_test.json"};

    void SetUp() override    { std::filesystem::remove(file_); }
    void TearDown() override { std::filesystem::remove(file_); }
};

TEST_F(JsonSampleRepositoryTest, EmptyFileReturnsEmptyList) {
    JsonRepository<Sample> repo(file_);
    EXPECT_TRUE(repo.findAll().empty());
}

TEST_F(JsonSampleRepositoryTest, SaveAndFindAll) {
    JsonRepository<Sample> repo(file_);
    repo.save({"S-001", "실리콘 웨이퍼-8인치", 30.0, 0.92, 100});
    repo.save({"S-002", "GaAs 웨이퍼-4인치",   45.0, 0.85,  50});

    auto items = repo.findAll();
    ASSERT_EQ(items.size(), 2u);
    EXPECT_EQ(items[0].id, "S-001");
    EXPECT_EQ(items[1].id, "S-002");
}

TEST_F(JsonSampleRepositoryTest, FindById) {
    JsonRepository<Sample> repo(file_);
    repo.save({"S-001", "실리콘 웨이퍼-8인치", 30.0, 0.92, 100});

    auto found = repo.findById("S-001");
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->name, "실리콘 웨이퍼-8인치");
    EXPECT_DOUBLE_EQ(found->yield, 0.92);
    EXPECT_EQ(found->stock, 100);

    EXPECT_FALSE(repo.findById("S-999").has_value());
}

TEST_F(JsonSampleRepositoryTest, Update) {
    JsonRepository<Sample> repo(file_);
    repo.save({"S-001", "실리콘 웨이퍼-8인치", 30.0, 0.92, 100});

    Sample updated{"S-001", "실리콘 웨이퍼-8인치", 30.0, 0.92, 200};
    repo.update(updated);

    auto result = repo.findById("S-001");
    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->stock, 200);
}

TEST_F(JsonSampleRepositoryTest, Remove) {
    JsonRepository<Sample> repo(file_);
    repo.save({"S-001", "실리콘 웨이퍼-8인치", 30.0, 0.92, 100});
    repo.save({"S-002", "GaAs 웨이퍼-4인치",   45.0, 0.85,  50});

    repo.remove("S-001");

    auto items = repo.findAll();
    ASSERT_EQ(items.size(), 1u);
    EXPECT_EQ(items[0].id, "S-002");
    EXPECT_FALSE(repo.findById("S-001").has_value());
}

TEST_F(JsonSampleRepositoryTest, PersistenceAcrossInstances) {
    {
        JsonRepository<Sample> repo(file_);
        repo.save({"S-001", "실리콘 웨이퍼-8인치", 30.0, 0.92, 100});
    }
    {
        JsonRepository<Sample> repo(file_);
        auto items = repo.findAll();
        ASSERT_EQ(items.size(), 1u);
        EXPECT_EQ(items[0].id, "S-001");
        EXPECT_EQ(items[0].stock, 100);
    }
}

TEST_F(JsonSampleRepositoryTest, SaveDuplicateIdThrows) {
    JsonRepository<Sample> repo(file_);
    Sample s{"S-001", "실리콘 웨이퍼", 30.0, 0.92, 100};
    repo.save(s);
    EXPECT_THROW(repo.save(s), std::runtime_error);
}

TEST_F(JsonSampleRepositoryTest, UpdateNonExistentThrows) {
    JsonRepository<Sample> repo(file_);
    EXPECT_THROW(
        repo.update({"S-999", "없는 시료", 30.0, 0.92, 0}),
        std::runtime_error);
}

TEST_F(JsonSampleRepositoryTest, RemoveNonExistentThrows) {
    JsonRepository<Sample> repo(file_);
    EXPECT_THROW(repo.remove("S-999"), std::runtime_error);
}

// ── Order 직렬화 / 상태 전환 테스트 ─────────────────────────────────────────

class JsonOrderRepositoryTest : public ::testing::Test {
protected:
    std::string file_{"temp_orders_test.json"};

    void SetUp() override    { std::filesystem::remove(file_); }
    void TearDown() override { std::filesystem::remove(file_); }
};

TEST_F(JsonOrderRepositoryTest, SaveAndFindOrder) {
    JsonRepository<Order> repo(file_);
    repo.save({"ORD-20260612-0001", "S-001", "삼성전자", 100, OrderStatus::RESERVED});

    auto found = repo.findById("ORD-20260612-0001");
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->customerName, "삼성전자");
    EXPECT_EQ(found->status, OrderStatus::RESERVED);
}

TEST_F(JsonOrderRepositoryTest, StatusTransitionPersists) {
    JsonRepository<Order> repo(file_);
    repo.save({"ORD-20260612-0001", "S-001", "삼성전자", 100, OrderStatus::RESERVED});

    Order o = repo.findById("ORD-20260612-0001").value();
    o.status = OrderStatus::CONFIRMED;
    repo.update(o);

    auto updated = repo.findById("ORD-20260612-0001");
    ASSERT_TRUE(updated.has_value());
    EXPECT_EQ(updated->status, OrderStatus::CONFIRMED);
}

TEST_F(JsonOrderRepositoryTest, AllStatusValuesSerializeCorrectly) {
    JsonRepository<Order> repo(file_);
    std::vector<OrderStatus> statuses{
        OrderStatus::RESERVED, OrderStatus::PRODUCING,
        OrderStatus::CONFIRMED, OrderStatus::RELEASE, OrderStatus::REJECTED
    };

    int idx = 0;
    for (auto status : statuses) {
        std::string id = "ORD-" + std::to_string(idx++);
        repo.save({id, "S-001", "고객", 1, status});
    }

    auto items = repo.findAll();
    ASSERT_EQ(items.size(), statuses.size());
    for (size_t i = 0; i < statuses.size(); ++i)
        EXPECT_EQ(items[i].status, statuses[i]);
}
